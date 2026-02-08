// shadowmapPS.h  (PS1)

const char* shadowmapPS = R"(
struct PS_INPUT {
    float4 Position          : POSITION;
    float2 UV                : TEXCOORD0;
    float3 Normal            : TEXCOORD1;
    float4 LightViewPosition1: TEXCOORD2;
    float4 LightViewPosition2: TEXCOORD3;   // local shadow
    float4 WorldPos          : TEXCOORD5;
};

#define USE_SHADOWS

float3 MaterialDiffuse : register(c0);
float3 LightDirection  : register(c1);
float4 LightDiffuse    : register(c2);
float4 AmbientColor    : register(c3);
float3 CameraPos       : register(c4);
float4 FogColor        : register(c5);
float2 FogRange        : register(c6);

// alpha->spec mask-hoz
float3 SpecularTrans   : register(c91);
float  SpecularPower   : register(c92);

sampler2D DiffuseTexture  : register(s0);
sampler2D SpecularTexture : register(s1); // SPHEREMAP
sampler2D ShadowMap2      : register(s3); // local shadow

float2 ClipToTex(float4 clip)
{
    float2 cs = clip.xy / max(clip.w, 0.00001);
    return float2(0.5f * cs.x, -0.5f * cs.y) + 0.5f;
}

// enyhe tone-compress, hogy ne égjen ki
float3 SoftClip(float3 x, float knee)
{
    float3 t = max(x - knee, 0.0);
    return x - t * (t / (t + 1.0));
}

// vibrance (nem tolja szét a bőrt/szürkét)
float3 Vibrance(float3 c, float amount)
{
    float l = dot(c, float3(0.299, 0.587, 0.114));
    float mx = max(c.r, max(c.g, c.b));
    float sat = mx - l;
    float k = saturate(amount * (1.0 - sat)); // kevésbé nyúl a már telített részekhez
    return lerp(float3(l,l,l), c, 1.0 + k);
}

float4 main(PS_INPUT input) : SV_TARGET
{
    if (dot(input.Normal, input.Normal) < 0.0001f)
        clip(-1);

    float4 col = tex2D(DiffuseTexture, input.UV);

    float alphaKeep = saturate(col.a);
    float specMask  = saturate(col.a);     // METIN2: alpha = spec mask (páncél/fegyver)

    float3 N = normalize(input.Normal);
    float3 V = normalize(CameraPos - input.WorldPos.xyz);
    float3 L = normalize(-LightDirection);

    float NdotL = saturate(dot(N, L));

    // ---- fények: napfény visszafogva, ambient stabil ----
    float3 amb = max(AmbientColor.rgb, float3(0.28f, 0.28f, 0.28f));
    float3 ld  = max(LightDiffuse.rgb,  float3(0.65f, 0.65f, 0.65f));

    // a napfény ne égessen: NdotL görbe enyhítés
    float Nl = pow(NdotL, 1.15f);

    float3 lightTerm = amb + (MaterialDiffuse * ld) * (0.85f * Nl);

    // ---- shadow ----
    float shadow = 0.0f;
#ifdef USE_SHADOWS
    float2 sUV = ClipToTex(input.LightViewPosition2);
    if (sUV.x >= 0.0f && sUV.x <= 1.0f && sUV.y >= 0.0f && sUV.y <= 1.0f)
    {
        float bias = 0.00006f;
        //float2 texel = float2(1.0/2048.0, 1.0/2048.0);
        float2 texel = float2(1.0/8192.0, 1.0/8192.0);

        float sum = 0.0f;
        [unroll] for (int x=-1; x<=1; ++x)
        [unroll] for (int y=-1; y<=1; ++y)
        {
            float d = tex2D(ShadowMap2, sUV + float2(x,y)*texel).r;
            sum += (input.LightViewPosition2.z - bias > d) ? 1.0f : 0.0f;
        }
        shadow = (sum / 9.0f);
        shadow *= 0.70f;  // ne sötétítsen agyon
    }
#endif

    // árnyékban is “élesen látszódjon”: ne vedd le túl mélyre
    float shadowMul = (1.0f - shadow * 0.75f);
    lightTerm *= shadowMul;

    // minimális base hogy sose haljon el
    float3 baseLight = max(lightTerm, float3(0.38f, 0.38f, 0.38f));

    // ---- alapszín: élénkítés + kis kontraszt ----
    float3 rgb = col.rgb * baseLight;

    // kis kontraszt (középtónusra)
    rgb = saturate((rgb - 0.5f) * 1.08f + 0.5f);

    // vibrance (élénkebb színek)
    rgb = Vibrance(rgb, 0.35f);

    // ---- SPHEREMAP SPECULAR (Metin2 feeling) ----
    float3 R = reflect(-V, N);
    float2 spUV = R.xy * 0.5f + 0.5f;
    spUV += SpecularTrans.xy * 0.02f;

    float3 envSpec = tex2D(SpecularTexture, spUV).rgb;

    // fresnel kicsit erősebb, hogy “hátulról” is legyen élet
    float fres = pow(1.0f - saturate(dot(N, V)), 2.6f);

    float3 H = normalize(L + V);
    float specDot = pow(saturate(dot(N, H)), 52.0f);

    // env + sun komponens, de a napfény ne legyen “lámpa”
    float envK = 0.14f + 0.28f * fres;
    float sunK = (0.06f + 0.55f * NdotL) * specDot;

    // SPEC erősítés, alpha maszk + power
    float specK = (envK + sunK) * (SpecularPower * 1.35f) * specMask;

    // shadow csökkenti, de nem nullázza
    specK *= lerp(1.0f, 0.60f, shadow);

    // spec hozzáadás: kicsit intenzívebb, de ne mossa ki
    rgb += envSpec * specK * 0.85f;

    // kiégés ellen
    rgb = SoftClip(rgb, 1.08f);

    // ---- fog ----
    float dist = length(input.WorldPos.xyz - CameraPos);
    float fogF = saturate((dist - FogRange.x) / max(FogRange.y - FogRange.x, 0.0001f));

    // simább köd, nem szürke fal
    fogF = pow(fogF, 1.5f);

    float4 outc;
    float3 fogColor = FogColor.rgb * 0.85f;
    outc.rgb = lerp(rgb, fogColor, fogF);

    outc.a   = alphaKeep;
    return outc;
}
)";


// shadowmapPS.h  (PS1)
// 
/*

const char* shadowmapPS = R"(
struct PS_INPUT {
    float4 Position           : POSITION;
    float2 UV                 : TEXCOORD0;
    float3 Normal             : TEXCOORD1;
    float4 LightViewPosition1 : TEXCOORD2;   // (ha nem használod, maradhat)
    float4 LightViewPosition2 : TEXCOORD3;   // local shadow (clip space)
    float4 WorldPos           : TEXCOORD5;
};

#define USE_SHADOWS

float3 MaterialDiffuse : register(c0);
float3 LightDirection  : register(c1);
float4 LightDiffuse    : register(c2);
float4 AmbientColor    : register(c3);
float3 CameraPos       : register(c4);
float4 FogColor        : register(c5);
float2 FogRange        : register(c6);

// metin-szerű spec mask / power
float3 SpecularTrans   : register(c91);   // xy offset (opcionális)
float  SpecularPower   : register(c92);   // spec erő

sampler2D DiffuseTexture  : register(s0);
sampler2D SpecularTexture : register(s1); // SPHEREMAP!
sampler2D ShadowMap2      : register(s3); // local shadow depth (R32F)

float2 ClipToTex(float4 clip)
{
    float invW = 1.0f / max(clip.w, 0.00001f);
    float2 cs  = clip.xy * invW;
    return float2(0.5f * cs.x, -0.5f * cs.y) + 0.5f;
}

float DepthNDC(float4 clip)
{
    // ugyanazt a teret hasonlítsd, mint amit a depth pass írt (általában z/w)
    return clip.z / max(clip.w, 0.00001f);
}

float3 SoftClip(float3 x, float knee)
{
    float3 t = max(x - knee, 0.0);
    return x - t * (t / (t + 1.0));
}

// egyszerű “vivid” grade (nem HDR, metin look)
float3 ApplyVivid(float3 c, float contrast, float sat)
{
    // contrast around 0.5
    c = (c - 0.5f) * contrast + 0.5f;

    // saturation
    float luma = dot(c, float3(0.299f, 0.587f, 0.114f));
    c = lerp(float3(luma,luma,luma), c, sat);

    return saturate(c);
}

float4 main(PS_INPUT input) : SV_TARGET
{
    if (dot(input.Normal, input.Normal) < 0.0001f)
        clip(-1);

    float4 col = tex2D(DiffuseTexture, input.UV);
    float alphaKeep = saturate(col.a);

    float3 N = normalize(input.Normal);
    float3 V = normalize(CameraPos - input.WorldPos.xyz);
    float3 L = normalize(-LightDirection);

    float NdotL = saturate(dot(N, L));

    // --- FÉNY: ne legyen túl “napfényes / kiégős” ---
    // Ambient legyen metin-szerűen stabil, direct meg legyen skálázva.
    float3 amb = max(AmbientColor.rgb, float3(0.22f, 0.22f, 0.22f));
    float3 ld  = max(LightDiffuse.rgb, float3(0.70f, 0.70f, 0.70f));

    // direct sunlight scale (túl erős napfény ellen)
    const float SUN_SCALE = 0.78f;      // 0.70..0.90
    const float NDL_GAMMA = 1.10f;      // 1.0..1.3 (kicsit puhít)
    float ndlSoft = pow(NdotL, NDL_GAMMA);

    float3 direct = (MaterialDiffuse * ld) * ndlSoft * SUN_SCALE;

    // --- SHADOW (élesebb, és csak a DIRECT-et vágja) ---
    float shadow = 0.0f;
#ifdef USE_SHADOWS
    float2 sUV = ClipToTex(input.LightViewPosition2);

    if (sUV.x >= 0.0f && sUV.x <= 1.0f && sUV.y >= 0.0f && sUV.y <= 1.0f)
    {
        float depth = DepthNDC(input.LightViewPosition2);

        // kevesebb blur, élesebb “metin” érzet
        float bias  = 0.00008f;              // acne: 0.00010..0.00018
        float2 texel = float2(1.0/2048.0, 1.0/2048.0);

        // 3x3 PCF, de kisebb radius -> élesebb
        float sum = 0.0f;
        [unroll] for (int x=-1; x<=1; ++x)
        [unroll] for (int y=-1; y<=1; ++y)
        {
            float2 o = float2(x,y) * texel * 0.75f;
            float d = tex2D(ShadowMap2, sUV + o).r;
            sum += (depth - bias > d) ? 1.0f : 0.0f;
        }
        shadow = sum / 9.0f;

        // shadow strength (ne legyen “fekete lyuk”, de látszódjon!)
        shadow *= 0.85f; // 0.70..0.95
    }
#endif

    // ambient + direct*(1-shadow) => életszerűbb, ha háttal vagy / árnyékban
    float3 lightTerm = amb + direct * (1.0f - shadow);

    // --- SPECULAR (Metin2: diffuse alpha maskot használunk) ---
    float specMask = col.a; // páncél/fegyver csillanás mask
    // FIGYELEM: ha van olyan textúra ahol alpha = transparency (pl haj),
    // akkor ott ez természetesen kisebb specet ad – ez a metin logika.

    // reflection spheremap
    float3 R = reflect(-V, N);
    float2 spUV = R.xy * 0.5f + 0.5f;
    spUV += SpecularTrans.xy * 0.02f;

    float3 envSpec = tex2D(SpecularTexture, spUV).rgb;

    // metin jelleg: spec “ott is van”, nem csak szembe napnál
    float fres = pow(1.0f - saturate(dot(N, V)), 2.6f);

    float3 H = normalize(L + V);
    float specDot = pow(saturate(dot(N, H)), 52.0f);

    // spec komponensek
    const float ENV_BASE = 0.12f;      // 0.08..0.18
    const float ENV_FRES = 0.30f;      // 0.20..0.45
    const float SUN_SPEC = 1.15f;      // 0.90..1.60 (spec erő)
    float envK = ENV_BASE + ENV_FRES * fres;

    // napfény csillanás: kevésbé agresszív, de legyen jelen
    float sunK = (0.08f + 0.92f * ndlSoft) * specDot * SUN_SPEC;

    float specK = (envK + sunK) * SpecularPower * specMask;

    // shadow csökkenti, de nem nullázza
    specK *= lerp(1.0f, 0.55f, shadow);

    // --- VÉGSŐ SZÍN ---
    float3 rgb = col.rgb * lightTerm;

    // spec hozzáadás (intenzívebb, de nem “viasz”)
    rgb += envSpec * specK * 0.90f;   // 0.75..1.10

    // színek élénkítése (kontraszt + sat)
    rgb = ApplyVivid(rgb, 1.10f, 1.12f);   // contrast, saturation

    // soft clip (ne égjen)
    rgb = SoftClip(rgb, 1.08f);

    // fog
    float dist = length(input.WorldPos.xyz - CameraPos);
    float fogF = saturate((dist - FogRange.x) / max(FogRange.y - FogRange.x, 0.0001f));

    float4 outc;
    outc.rgb = lerp(rgb, FogColor.rgb, fogF);
    outc.a = alphaKeep;
    return outc;
}
)";
*/