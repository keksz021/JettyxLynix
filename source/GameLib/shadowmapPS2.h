const char* shadowmapPS2 = R"(
struct PS_INPUT
{
    float4 Position : POSITION;
    float2 UV : TEXCOORD0;
    float3 Normal : TEXCOORD1;
    float4 LightViewPosition : TEXCOORD2;
    float4 WorldPos : TEXCOORD3;
};

float3 MaterialDiffuse   : register(c0);
float3 LightDirection    : register(c1);
float4 LightDiffuse      : register(c2);
float4 AmbientColor      : register(c3);
float3 CameraPos         : register(c4);
float4 FogColor          : register(c5);
float2 FogRange          : register(c6);

float3 MaterialSpecular  : register(c7);
float  Shininess         : register(c8);
float3 LightSpecular     : register(c9);
float  SHADOW_PCF_TAPS   : register(c10); // 9.0 vagy 25.0 floatként
float  SpecularLight     : register(c11);
float2 ShadowTexelSize   : register(c12);

sampler2D DiffuseTexture : register(s0);
sampler2D SpecularMap    : register(s1); // spheremap
sampler2D ShadowMap      : register(s3); // shadow depth

float2 clipSpaceToTextureSpace(float4 clipSpace)
{
    float2 cs = clipSpace.xy / max(clipSpace.w, 1e-6);
    return float2(0.5f * cs.x, -0.5f * cs.y) + 0.5f;
}

float ShadowMul(float2 uv, float currDepth)
{
    const float ShadowMin = 0.60f;
    const float Bias      = 0.0006f;

    if (uv.x < 0.0f || uv.x > 1.0f || uv.y < 0.0f || uv.y > 1.0f)
        return 1.0f;

    // PS2: 3x3 PCF (9 taps)
    float occ = 0.0f;
    int taps = 0;

    [unroll]
    for (int y = -1; y <= 1; ++y)
    {
        [unroll]
        for (int x = -1; x <= 1; ++x)
        {
            float2 o = float2(x, y) * ShadowTexelSize;
            float d  = tex2D(ShadowMap, uv + o).r;
            occ += ((currDepth - Bias) > d) ? 1.0f : 0.0f;
            taps++;
        }
    }

    float shadow = occ / max(taps, 1);
    return lerp(1.0f, ShadowMin, shadow);
}

float4 main(PS_INPUT input) : SV_TARGET
{
    if (dot(input.Normal, input.Normal) < 0.1f)
    {
        clip(-1);
        return float4(0,0,0,0);
    }

    float4 tex = tex2D(DiffuseTexture, input.UV);

    float3 N = normalize(input.Normal);
    float3 L = normalize(-LightDirection);
    float3 V = normalize(CameraPos - input.WorldPos.xyz);

    float ndl = saturate(dot(N, L));

    // metin-bright baseline
    float3 base = tex.rgb * MaterialDiffuse;
    float3 amb  = base * AmbientColor.rgb;     // c3 0.50..0.65
    float3 dif  = base * LightDiffuse.rgb * ndl;

    float2 suv = clipSpaceToTextureSpace(input.LightViewPosition);
    float  currDepth = input.LightViewPosition.z / max(input.LightViewPosition.w, 1e-6);

    float shadowMul = ShadowMul(suv, currDepth);

    float3 lit = (amb + dif) * shadowMul;

    // Specular
    if (SpecularLight > 0.001f)
    {
        float3 R = reflect(-L, N);
        float specN = pow(saturate(dot(V, R)), max(Shininess, 1.0f));

        float2 spUV = float2(R.x * 0.5f + 0.5f, -R.y * 0.5f + 0.5f);
        float3 sp   = tex2D(SpecularMap, spUV).rgb;

        float3 spec = sp * specN * MaterialSpecular * LightSpecular * SpecularLight;

        lit += spec * (0.35f + 0.65f * shadowMul);
    }

    // Fog
    float fogStart = FogRange.x;
    float fogEnd   = FogRange.y;
    float dist     = length(input.WorldPos.xyz - CameraPos);
    float fogF     = saturate((dist - fogStart) / max(fogEnd - fogStart, 1e-3));

    float4 outCol = float4(lit, tex.a);
    return lerp(outCol, FogColor, fogF);
}
)";
