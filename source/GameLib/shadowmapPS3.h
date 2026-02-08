// shadowmapPS3.h (FIXED)
const char* shadowmapPS3 = R"(
struct PS_INPUT
{
    float4 Position : POSITION;
    float2 UV : TEXCOORD0;
    float3 Normal : TEXCOORD1;
    float4 LightViewPosition : TEXCOORD2;
    float4 WorldPos : TEXCOORD3;
    float3 Tangent : TEXCOORD4; // most nem használjuk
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
int    SHADOW_PCF_TAPS   : register(c10);   // pl. 9 vagy 25
float  SpecularLight     : register(c11);   // 0..1
float2 ShadowTexelSize   : register(c12);   // (1/width, 1/height)

sampler2D DiffuseTexture : register(s0);
sampler2D SpecularMap    : register(s1);    // spheremap.jpg
sampler2D ShadowMap      : register(s3);    // shadow depth

float2 clipSpaceToTextureSpace(float4 clipSpace)
{
    float2 cs = clipSpace.xy / max(clipSpace.w, 1e-6);
    return float2(0.5f * cs.x, -0.5f * cs.y) + 0.5f;
}

float SampleShadowPCF(float2 uv, float currDepth)
{
    // ShadowMin: metin-bright lookhoz árnyékban se legyen fekete
    const float ShadowMin = 0.60f;
    const float Bias      = 0.0006f;

    // gyors “clamp” borderre
    if (uv.x < 0.0f || uv.x > 1.0f || uv.y < 0.0f || uv.y > 1.0f)
        return 1.0f;

    // egyszerû PCF taps (3x3 ha 9, 5x5 ha 25)
    float occ = 0.0f;
    int halfW = (SHADOW_PCF_TAPS >= 25) ? 2 : 1;
    int taps  = 0;

    [unroll]
    for (int y = -2; y <= 2; ++y)
    {
        [unroll]
        for (int x = -2; x <= 2; ++x)
        {
            if (abs(x) > halfW || abs(y) > halfW) continue;

            float2 o = float2(x, y) * ShadowTexelSize;
            float d  = tex2D(ShadowMap, uv + o).r;

            // 1 = árnyék (occluded)
            occ += ((currDepth - Bias) > d) ? 1.0f : 0.0f;
            taps++;
        }
    }

    float shadow = occ / max(taps, 1);
    // shadowFactor: 1 = fényben, ShadowMin = full árnyékban
    return lerp(1.0f, ShadowMin, shadow);
}

float4 main(PS_INPUT input) : SV_TARGET
{
    // --- villanás ellen: ha nincs normál (félkész), ne rajzoljunk ---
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

    // Metin-bright baseline: Ambient erõsebb
    float3 base = tex.rgb * MaterialDiffuse;
    float3 amb  = base * AmbientColor.rgb;            // c3-at 0.50..0.65-re érdemes állítani
    float3 dif  = base * LightDiffuse.rgb * ndl;

    // Shadow
    float2 suv = clipSpaceToTextureSpace(input.LightViewPosition);
    float  currDepth = input.LightViewPosition.z / max(input.LightViewPosition.w, 1e-6);
    float  shadowMul = SampleShadowPCF(suv, currDepth);

    float3 lit = (amb + dif) * shadowMul;

    // Specular (spheremap + phong)
    if (SpecularLight > 0.001f)
    {
        float3 R = reflect(-L, N);
        float  specN = pow(saturate(dot(V, R)), max(Shininess, 1.0f));

        // spheremap mintavétel: V vagy R alapján (itt R-bõl)
        float2 spUV = float2(R.x * 0.5f + 0.5f, -R.y * 0.5f + 0.5f);
        float3 sp   = tex2D(SpecularMap, spUV).rgb;

        float3 spec = sp * specN * MaterialSpecular * LightSpecular * SpecularLight;

        // árnyékban se tûnjön el teljesen, de csökkenjen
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
