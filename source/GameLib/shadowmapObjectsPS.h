const char* shadowmapObjectsPS = R"(
struct PS_INPUT {
    float4 Position           : POSITION;
    float2 UV                 : TEXCOORD0;
    float3 Normal             : TEXCOORD1;
    float4 LightViewPosition1 : TEXCOORD2; // shadow proj
    float4 WorldPos           : TEXCOORD4;
};

float3 MaterialDiffuse : register(c0);
float3 LightDirection  : register(c1);
float4 LightDiffuse    : register(c2);
float4 AmbientColor    : register(c3);
float3 CameraPos       : register(c4);
float4 FogColor        : register(c5);
float2 FogRange        : register(c6);

sampler2D DiffuseTexture : register(s0);
sampler2D ShadowMap1     : register(s2);

float2 ClipToTex(float4 clip)
{
    float2 cs = clip.xy / max(clip.w, 0.00001);
    return float2(0.5f * cs.x, -0.5f * cs.y) + 0.5f;
}

float3 BoostSaturation(float3 c, float sat)
{
    float l = dot(c, float3(0.2126, 0.7152, 0.0722));
    return lerp(float3(l,l,l), c, sat);
}

float FogFactor(float dist, float2 range)
{
    float f = saturate((dist - range.x) / max(range.y - range.x, 0.0001f));
    return f * f * (3.0f - 2.0f * f);
}

// 5x5 Élesített Árnyék
float ShadowPCF_5x5(float4 lightClip)
{
    float2 uv = ClipToTex(lightClip);
    if (uv.x < 0.0 || uv.x > 1.0 || uv.y < 0.0 || uv.y > 1.0)
        return 0.0;

    float z = lightClip.z;
    float bias = 0.00006f; 
    float2 texel = float2(1.0/8192.0, 1.0/8192.0);
    float spread = 0.7f; // 0.7 = Borotvaéles

    float s = 0.0f;
    [unroll] for (int x = -2; x <= 2; ++x)
    {
        [unroll] for (int y = -2; y <= 2; ++y)
        {
            float d = tex2D(ShadowMap1, uv + float2(x, y) * texel * spread).r;
            s += (z - bias > d) ? 1.0f : 0.0f;
        }
    }
    return s / 25.0f;
}

float4 main(PS_INPUT input) : SV_TARGET
{
    // --- FÉNYERÕ SZABÁLYZÁS ---
    // Ha túl sötét, írd át 1.0-ra. Ha még mindig túl világos, vedd le 0.7-re.
    float GlobalBrightness = 0.55f; 

    float4 Color = tex2D(DiffuseTexture, input.UV);
    if (Color.a < 0.1f) discard;

    float3 N = normalize(input.Normal);
    float3 L = normalize(-LightDirection); 
    float NdotL = saturate(dot(N, L));

    // Alap fényerõ csökkentve: 0.35 -> 0.25 (hogy ne világítson sötétben)
    float3 amb = max(AmbientColor.rgb, float3(0.25, 0.25, 0.25));
    // Direkt fény ereje csökkentve: 0.8 -> 0.7
    float3 diff = LightDiffuse.rgb * 0.7f * NdotL;
    
    float3 light = amb + diff;

    // --- Árnyék ---
    float shadow = ShadowPCF_5x5(input.LightViewPosition1);
    shadow *= 0.85f; 
    float shadowMul = 1.0f - shadow;
    
    // Szín összeállítás
    float3 rgb = Color.rgb * light * shadowMul;

    // --- POST PROCESS ---
    
    // 1. ITT ALKALMAZZUK A FÉNYERÕ CSÖKKENTÉST
    rgb *= GlobalBrightness;

    // 2. Szaturáció (kicsit visszavettem 1.10-rõl 1.05-re, hogy ne égjen ki)
    rgb = BoostSaturation(rgb, 1.05f);
    
    // 3. Kontraszt
    rgb = saturate((rgb - 0.5f) * 1.05f + 0.5f);

    // 4. Élesítés (Sharpen)
    float3 sharp = Color.rgb * GlobalBrightness * 2.0 - tex2D(DiffuseTexture, input.UV + 0.0005).rgb * GlobalBrightness;
    rgb = lerp(rgb, sharp, 0.15f);

    // --- Köd ---
    float dist = length(input.WorldPos.xyz - CameraPos);
    float fogF = FogFactor(dist, FogRange);
    rgb = lerp(rgb, FogColor.rgb, fogF);

    return float4(rgb, Color.a);
}
)";