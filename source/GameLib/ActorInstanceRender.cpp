#include "StdAfx.h"
#include "../eterLib/StateManager.h"
#if defined(ANK_SYSTEM_GRAPHICS)
#include "../GameLib/MapManager.h"
#endif
#include "ActorInstance.h"
#if defined(ANK_SYSTEM_GRAPHICS)
#include "../UserInterface/PythonBackground.h"
#include "../EterLib/Camera.h"
#include <random>
#endif

bool CActorInstance::ms_isDirLine = false;

#if defined(ANK_SYSTEM_GRAPHICS)

static inline void ANK_ResetActorShaderLeak()
{
	// Shader off
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	// Tex slots null
	STATEMANAGER.SetTexture(0, nullptr);
	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	// Disable extra stages (fixed pipeline leak)
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	// No legacy lighting/spec leak
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_SPECULARENABLE, FALSE);
}

static inline void ANK_SetCommonActorPSConstants(
	const D3DMATERIAL9& material,
	const D3DLIGHT9& light,
	const D3DXVECTOR3& sunDirNormalized,
	const D3DVECTOR& eye,
	const DWORD fogColor,
	const float fogStart,
	const float fogEnd)
{
	// c0: MaterialDiffuse
	{
		D3DXVECTOR4 c0(material.Diffuse.r, material.Diffuse.g, material.Diffuse.b, 1.0f);
		STATEMANAGER.SetPixelShaderConstant(0, (float*)&c0, 1);
	}

	// c1: LightDirection
	{
		D3DXVECTOR4 c1(sunDirNormalized.x, sunDirNormalized.y, sunDirNormalized.z, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(1, (float*)&c1, 1);
	}

	// c2: LightDiffuse
	{
		D3DXVECTOR4 c2(light.Diffuse.r, light.Diffuse.g, light.Diffuse.b, light.Diffuse.a);
		STATEMANAGER.SetPixelShaderConstant(2, (float*)&c2, 1);
	}

	// c3: Ambient baseline (METIN LOOK) 0.50..0.65
	{
		D3DXVECTOR4 c3(0.55f, 0.55f, 0.55f, 1.0f);
		STATEMANAGER.SetPixelShaderConstant(3, (float*)&c3, 1);
	}

	// c4: CameraPos
	{
		D3DXVECTOR4 c4(eye.x, eye.y, eye.z, 1.0f);
		STATEMANAGER.SetPixelShaderConstant(4, (float*)&c4, 1);
	}

	// c5: FogColor
	{
		D3DXCOLOR fc(fogColor);
		D3DXVECTOR4 c5(fc.r, fc.g, fc.b, fc.a);
		STATEMANAGER.SetPixelShaderConstant(5, (float*)&c5, 1);
	}

	// c6: FogRange
	{
		D3DXVECTOR4 c6(fogStart, fogEnd, 0.0f, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(6, (float*)&c6, 1);
	}

	// PS2/PS3 extra defaults (harmless PS1-en is)
	{
		D3DXVECTOR4 c7(1.0f, 1.0f, 1.0f, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(7, (float*)&c7, 1);

		float c8 = 18.0f; // shininess
		STATEMANAGER.SetPixelShaderConstant(8, &c8, 1);

		D3DXVECTOR4 c9(1.0f, 1.0f, 1.0f, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(9, (float*)&c9, 1);

		// c11: spec enable
		float c11 = 1.0f;
		STATEMANAGER.SetPixelShaderConstant(11, &c11, 1);

		// c12: ShadowTexelSize (shadowmap 2048 default)
		D3DXVECTOR4 c12(1.0f / 2048.0f, 1.0f / 2048.0f, 0.0f, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(12, (float*)&c12, 1);
	}

	// PS1 spec controls (c91/c92)
	{
		// c92 = SpecularPower -> próbáld 0.9..1.4 között
		float c92 = 1.0f;
		STATEMANAGER.SetPixelShaderConstant(92, &c92, 1);

		// c91 = SpecularTrans (most 0,0 ok)
		D3DXVECTOR4 c91(0.0f, 0.0f, 0.0f, 0.0f);
		STATEMANAGER.SetPixelShaderConstant(91, (float*)&c91, 1);


	}
}

static inline void ANK_SetCommonActorVSConstants(
	const D3DXMATRIX& lightViewProj1,
	const D3DXMATRIX& lightViewProj2)
{
	// c20: World (transpose)
	D3DXMATRIX worldMat;
	STATEMANAGER.GetTransform(D3DTS_WORLD, &worldMat);
	D3DXMatrixTranspose(&worldMat, &worldMat);
	STATEMANAGER.SetVertexShaderConstant(20, (const float*)(&worldMat), 4);

	// c4: ViewProj (transpose)
	D3DXMATRIX viewMat, projMat, viewProjMat;
	STATEMANAGER.GetTransform(D3DTS_VIEW, &viewMat);
	STATEMANAGER.GetTransform(D3DTS_PROJECTION, &projMat);
	D3DXMatrixMultiplyTranspose(&viewProjMat, &viewMat, &projMat);
	STATEMANAGER.SetVertexShaderConstant(4, (const float*)(&viewProjMat), 4);

	// c8/c16: LightViewProj1/2
	STATEMANAGER.SetVertexShaderConstant(8, (const float*)(&lightViewProj1), 4);
	STATEMANAGER.SetVertexShaderConstant(16, (const float*)(&lightViewProj2), 4);

	// c29: SpecularMatrix (identity)
	D3DXMATRIX specMat;
	D3DXMatrixIdentity(&specMat);
	STATEMANAGER.SetVertexShaderConstant(29, (const float*)(&specMat), 4);
}


// returns true if shader applied
static inline bool ANK_ApplyCharacterShadowShader(CActorInstance* self)
{
	auto* FlyManager = CFlyingManager::InstancePtr();
	auto* MapManager = FlyManager ? FlyManager->GetMapManagerPtr() : nullptr;
	if (!MapManager || !MapManager->IsMapOutdoor() || !MapManager->IsMapReady())
		return false;

	if (Frustum::Instance().graphicsLevel <= 0)
		return false;

	if (self->GetAlphaValue() != 1.0f)
		return false;

	auto& OutDoor = MapManager->GetMapOutdoorRef();

	// 1) leak reset (megelőzi a “régi metin” 1 frame-es állapotát)
	ANK_ResetActorShaderLeak();

	// 2) fog OFF (shader kezeli)
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

	// 3) Shader pointers (ezeket nevezd át, ha nálad más)
	if (!OutDoor.m_lpShadowMapVertexShaderMain || !OutDoor.m_lpShadowMapPixelShaderMain)
		return false;

	STATEMANAGER.SetVertexShader(OutDoor.m_lpShadowMapVertexShaderMain);
	STATEMANAGER.SetPixelShader(OutDoor.m_lpShadowMapPixelShaderMain);

	// 4) VS constants
	ANK_SetCommonActorVSConstants(OutDoor.m_MatLightViewProj, OutDoor.m_MatLightViewProj2);

	// 5) PS constants
	D3DMATERIAL9 material;
	STATEMANAGER.GetMaterial(&material);

	D3DLIGHT9 light;
	STATEMANAGER.GetLight(0, &light);

	D3DXVECTOR3 sunDir = OutDoor.current_v3SunPosition;
	if (D3DXVec3LengthSq(&sunDir) > 0.0001f) D3DXVec3Normalize(&sunDir, &sunDir);
	else sunDir = D3DXVECTOR3(0.0f, -1.0f, 0.0f);

	D3DVECTOR eye = CCameraManager::instance().GetCurrentCamera()->GetEye();

	DWORD fogColor = 0;
	STATEMANAGER.GetRenderState(D3DRS_FOGCOLOR, &fogColor);

	DWORD fogStartDW = 0, fogEndDW = 0;
	STATEMANAGER.GetRenderState(D3DRS_FOGSTART, &fogStartDW);
	STATEMANAGER.GetRenderState(D3DRS_FOGEND, &fogEndDW);
	float fogStart = *(float*)&fogStartDW;
	float fogEnd = *(float*)&fogEndDW;

	ANK_SetCommonActorPSConstants(material, light, sunDir, eye, fogColor, fogStart, fogEnd);

	// 6) Samplers (EGYSÉGES!)
	// s3 shadowmap
	STATEMANAGER.SetTexture(3, OutDoor.m_lpCharacterShadowMapTexture4);

	// s1 specular spheremap
	STATEMANAGER.SetTexture(1, Frustum::Instance().specularTexture);

	return true;
}

static inline void ANK_CleanupAfterActor()
{
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	STATEMANAGER.SetTexture(0, nullptr);
	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
}

#endif // ANK_SYSTEM_GRAPHICS




bool CActorInstance::IsDirLine()
{
	return ms_isDirLine;
}

void CActorInstance::ShowDirectionLine(bool isVisible)
{
	ms_isDirLine = isVisible;
}

void CActorInstance::SetMaterialColor(DWORD dwColor)
{
	if (m_pkHorse)
		m_pkHorse->SetMaterialColor(dwColor);

	m_dwMtrlColor &= 0xff000000;
	m_dwMtrlColor |= (dwColor & 0x00ffffff);
}

void CActorInstance::SetMaterialAlpha(DWORD dwAlpha)
{
	m_dwMtrlAlpha = dwAlpha;
}

#if defined(ANK_SYSTEM_GRAPHICS)
float shiness2 = 15.0f;
float timer = 0.0f;
#endif


void CActorInstance::OnRender()
{
#if defined(ANK_SYSTEM_GRAPHICS)
	D3DMATERIAL9 kMtrl;
#else
	D3DMATERIAL8 kMtrl;
#endif
	STATEMANAGER.GetMaterial(&kMtrl);

	kMtrl.Diffuse = D3DXCOLOR(m_dwMtrlColor);
	STATEMANAGER.SetMaterial(&kMtrl);

	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

#if defined(ANK_SYSTEM_GRAPHICS)
	// --- STATE SAVE ---
	DWORD oldFogEnable = 0, oldLighting = 0, oldSpecEnable = 0;
	STATEMANAGER.GetRenderState(D3DRS_FOGENABLE, &oldFogEnable);
	STATEMANAGER.GetRenderState(D3DRS_LIGHTING, &oldLighting);
	STATEMANAGER.GetRenderState(D3DRS_SPECULARENABLE, &oldSpecEnable);

	auto* FlyManager = CFlyingManager::InstancePtr();
	auto* MapManager = FlyManager ? FlyManager->GetMapManagerPtr() : nullptr;

	// --- HARD RESET (villanás + öröklés ellen) ---
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	STATEMANAGER.SetTexture(0, nullptr);
	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	// legacy fixed pipeline ne szóljon bele
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_SPECULARENABLE, FALSE);

	// --- SHADER APPLY ---
	if (Frustum::Instance().graphicsLevel > 0 &&
		m_fAlphaValue == 1.0f &&
		MapManager && MapManager->IsMapOutdoor() && MapManager->IsMapReady())
	{
		auto& OutDoor = MapManager->GetMapOutdoorRef();

		if (OutDoor.m_lpShadowMapVertexShaderMain && OutDoor.m_lpShadowMapPixelShaderMain)
		{
			// shader kezeli a ködöt
			STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

			STATEMANAGER.SetVertexShader(OutDoor.m_lpShadowMapVertexShaderMain);
			STATEMANAGER.SetPixelShader(OutDoor.m_lpShadowMapPixelShaderMain);

			// ---------- VS constants ----------
			// c20: World (transpose)
			D3DXMATRIX worldMat;
			STATEMANAGER.GetTransform(D3DTS_WORLD, &worldMat);
			D3DXMatrixTranspose(&worldMat, &worldMat);
			STATEMANAGER.SetVertexShaderConstant(20, (const float*)(&worldMat), 4);

			// c4: ViewProj (transpose)
			D3DXMATRIX viewMat, projMat, viewProjMat;
			STATEMANAGER.GetTransform(D3DTS_VIEW, &viewMat);
			STATEMANAGER.GetTransform(D3DTS_PROJECTION, &projMat);
			D3DXMatrixMultiplyTranspose(&viewProjMat, &viewMat, &projMat);
			STATEMANAGER.SetVertexShaderConstant(4, (const float*)(&viewProjMat), 4);

			// c8/c16: LightViewProj1/2
			STATEMANAGER.SetVertexShaderConstant(8, (const float*)(&OutDoor.m_MatLightViewProj), 4);
			STATEMANAGER.SetVertexShaderConstant(16, (const float*)(&OutDoor.m_MatLightViewProj2), 4);

			// c29: SpecularMatrix (ha a VS használja) - identity
			D3DXMATRIX specMat;
			D3DXMatrixIdentity(&specMat);
			STATEMANAGER.SetVertexShaderConstant(29, (const float*)(&specMat), 4);

			// ---------- PS constants ----------
			D3DMATERIAL9 material;
			STATEMANAGER.GetMaterial(&material);

			D3DLIGHT9 light;
			STATEMANAGER.GetLight(0, &light);

			// c0: MaterialDiffuse
			{
				D3DXVECTOR4 c0(material.Diffuse.r, material.Diffuse.g, material.Diffuse.b, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(0, (float*)&c0, 1);
			}

			// c1: LightDirection (normalized)
			D3DXVECTOR3 sunDir = OutDoor.current_v3SunPosition;
			if (D3DXVec3LengthSq(&sunDir) > 0.0001f) D3DXVec3Normalize(&sunDir, &sunDir);
			else sunDir = D3DXVECTOR3(0.0f, -1.0f, 0.0f);
			{
				D3DXVECTOR4 c1(sunDir.x, sunDir.y, sunDir.z, 0.0f);
				STATEMANAGER.SetPixelShaderConstant(1, (float*)&c1, 1);
			}

			// c2: LightDiffuse
			{
				D3DXVECTOR4 c2(light.Diffuse.r, light.Diffuse.g, light.Diffuse.b, light.Diffuse.a);
				STATEMANAGER.SetPixelShaderConstant(2, (float*)&c2, 1);
			}

			// c3: Ambient (metin look)
			{
				D3DXVECTOR4 c3(0.55f, 0.55f, 0.55f, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(3, (float*)&c3, 1);
			}

			// c4: CameraPos
			{
				D3DVECTOR eye = CCameraManager::instance().GetCurrentCamera()->GetEye();
				D3DXVECTOR4 c4(eye.x, eye.y, eye.z, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(4, (float*)&c4, 1);
			}

			// c5: FogColor
			{
				DWORD fogColor = 0;
				STATEMANAGER.GetRenderState(D3DRS_FOGCOLOR, &fogColor);
				D3DXCOLOR fc(fogColor);
				D3DXVECTOR4 c5(fc.r, fc.g, fc.b, fc.a);
				STATEMANAGER.SetPixelShaderConstant(5, (float*)&c5, 1);
			}

			// c6: FogRange
			{
				DWORD fsDW = 0, feDW = 0;
				STATEMANAGER.GetRenderState(D3DRS_FOGSTART, &fsDW);
				STATEMANAGER.GetRenderState(D3DRS_FOGEND, &feDW);
				float fogStart = *(float*)&fsDW;
				float fogEnd = *(float*)&feDW;
				D3DXVECTOR4 c6(fogStart, fogEnd, 0.0f, 0.0f);
				STATEMANAGER.SetPixelShaderConstant(6, (float*)&c6, 1);
			}

			// c91/c92: SpecularTrans / SpecularPower
			{
				D3DXVECTOR4 c91(0.0f, 0.0f, 0.0f, 0.0f);  // offset ne nagyon kell
				STATEMANAGER.SetPixelShaderConstant(91, (float*)&c91, 1);

				float c92 = 1.15f; // <- EZ ADJA A “METIN” CSILLOGÁST (0.8..1.8)
				STATEMANAGER.SetPixelShaderConstant(92, &c92, 1);
			}

			// ---------- Samplers ----------
			// s1 = SPHEREMAP
			STATEMANAGER.SetTexture(1, Frustum::Instance().specularTexture);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

			// s3 = local shadowmap
			if (OutDoor.m_lpCharacterShadowMapTexture4)
				STATEMANAGER.SetTexture(3, OutDoor.m_lpCharacterShadowMapTexture4);
		}
	}
#endif // ANK_SYSTEM_GRAPHICS

	// --- DRAW ---
	switch (m_iRenderMode)
	{
	case RENDER_MODE_NORMAL:
		BeginDiffuseRender();  RenderWithOneTexture();      EndDiffuseRender();
		BeginOpacityRender();  BlendRenderWithOneTexture(); EndOpacityRender();
		break;

	case RENDER_MODE_BLEND:
		if (m_fAlphaValue == 1.0f)
		{
			BeginDiffuseRender();  RenderWithOneTexture();      EndDiffuseRender();
			BeginOpacityRender();  BlendRenderWithOneTexture(); EndOpacityRender();
		}
		else if (m_fAlphaValue > 0.0f)
		{
			BeginBlendRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndBlendRender();
		}
		break;

	case RENDER_MODE_ADD:
		BeginAddRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndAddRender();
		break;

	case RENDER_MODE_MODULATE:
		BeginModulateRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndModulateRender();
		break;
	}

	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);

#if defined(ANK_SYSTEM_GRAPHICS)
	// --- CLEANUP ---
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, oldFogEnable);
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, oldLighting);
	STATEMANAGER.SetRenderState(D3DRS_SPECULARENABLE, oldSpecEnable);
#endif

	// material reset
	kMtrl.Diffuse = D3DXCOLOR(0xffffffff);
	STATEMANAGER.SetMaterial(&kMtrl);

	// direction line (marad ahogy volt)
	if (ms_isDirLine)
	{
		D3DXVECTOR3 kD3DVt3Cur(m_x, m_y, m_z);

		D3DXVECTOR3 kD3DVt3LookDir(0.0f, -1.0f, 0.0f);
		D3DXMATRIX kD3DMatLook;
		D3DXMatrixRotationZ(&kD3DMatLook, D3DXToRadian(GetRotation()));
		D3DXVec3TransformCoord(&kD3DVt3LookDir, &kD3DVt3LookDir, &kD3DMatLook);
		D3DXVec3Scale(&kD3DVt3LookDir, &kD3DVt3LookDir, 200.0f);
		D3DXVec3Add(&kD3DVt3LookDir, &kD3DVt3LookDir, &kD3DVt3Cur);

		D3DXVECTOR3 kD3DVt3AdvDir(0.0f, -1.0f, 0.0f);
		D3DXMATRIX kD3DMatAdv;
		D3DXMatrixRotationZ(&kD3DMatAdv, D3DXToRadian(GetAdvancingRotation()));
		D3DXVec3TransformCoord(&kD3DVt3AdvDir, &kD3DVt3AdvDir, &kD3DMatAdv);
		D3DXVec3Scale(&kD3DVt3AdvDir, &kD3DVt3AdvDir, 200.0f);
		D3DXVec3Add(&kD3DVt3AdvDir, &kD3DVt3AdvDir, &kD3DVt3Cur);

		static CScreen s_kScreen;

		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
#if defined(DIRECTX9)
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
#else
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
#endif
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, FALSE);
#if defined(DIRECTX9)
		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);
#else
		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
#endif
		s_kScreen.SetDiffuseColor(1.0f, 1.0f, 0.0f);
		s_kScreen.RenderLine3d(kD3DVt3Cur.x, kD3DVt3Cur.y, kD3DVt3Cur.z,
			kD3DVt3AdvDir.x, kD3DVt3AdvDir.y, kD3DVt3AdvDir.z);

		s_kScreen.SetDiffuseColor(0.0f, 1.0f, 1.0f);
		s_kScreen.RenderLine3d(kD3DVt3Cur.x, kD3DVt3Cur.y, kD3DVt3Cur.z,
			kD3DVt3LookDir.x, kD3DVt3LookDir.y, kD3DVt3LookDir.z);

		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);
		STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);

		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAOP);

#if defined(DIRECTX9)
		STATEMANAGER.RestoreFVF();
#else
		STATEMANAGER.RestoreVertexShader();
#endif
	}
}


/*
void CActorInstance::OnRender()
{
#if defined(ANK_SYSTEM_GRAPHICS)
	D3DMATERIAL9 kMtrl;
#else
	D3DMATERIAL8 kMtrl;
#endif
	STATEMANAGER.GetMaterial(&kMtrl);

	// saját material szín
	kMtrl.Diffuse = D3DXCOLOR(m_dwMtrlColor);
	STATEMANAGER.SetMaterial(&kMtrl);

	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

#if defined(ANK_SYSTEM_GRAPHICS)
	// =========================
	// STATE MENTÉS (villanás / öröklés ellen)
	// =========================
	DWORD oldFogEnable = 0, oldLighting = 0, oldSpecEnable = 0;
	STATEMANAGER.GetRenderState(D3DRS_FOGENABLE, &oldFogEnable);
	STATEMANAGER.GetRenderState(D3DRS_LIGHTING, &oldLighting);
	STATEMANAGER.GetRenderState(D3DRS_SPECULARENABLE, &oldSpecEnable);

	// =========================
	// HARD RESET (előző draw leak ellen)  <-- EZ a villanás ellenszere
	// =========================
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	STATEMANAGER.SetTexture(0, nullptr);
	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	// régi metin fixed pipeline “megvilágítás” leak OFF
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_SPECULARENABLE, FALSE);

	// =========================
	// Shader apply (csak ha tényleg lehet)
	// =========================
	bool shaderApplied = false;

	auto* FlyManager = CFlyingManager::InstancePtr();
	auto* MapManager = FlyManager ? FlyManager->GetMapManagerPtr() : nullptr;

	if (Frustum::Instance().graphicsLevel > 0 &&
		m_fAlphaValue == 1.0f &&
		MapManager && MapManager->IsMapOutdoor() && MapManager->IsMapReady())
	{
		auto& OutDoor = MapManager->GetMapOutdoorRef();

		if (OutDoor.m_lpShadowMapVertexShaderMain && OutDoor.m_lpShadowMapPixelShaderMain)
		{
			shaderApplied = true;

			// shader kezeli -> DX fog OFF
			STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

			STATEMANAGER.SetVertexShader(OutDoor.m_lpShadowMapVertexShaderMain);
			STATEMANAGER.SetPixelShader(OutDoor.m_lpShadowMapPixelShaderMain);

			// =========================
			// VS CONSTANTS (NINCS ms_lpd3dDevice!)
			// =========================
			// c20: World (transpose)
			D3DXMATRIX worldMat;
			STATEMANAGER.GetTransform(D3DTS_WORLD, &worldMat);
			D3DXMatrixTranspose(&worldMat, &worldMat);
			STATEMANAGER.SetVertexShaderConstant(20, (const float*)(&worldMat), 4);

			// c4: ViewProj (transpose)
			D3DXMATRIX viewMat, projMat, viewProjMat;
			STATEMANAGER.GetTransform(D3DTS_VIEW, &viewMat);
			STATEMANAGER.GetTransform(D3DTS_PROJECTION, &projMat);
			D3DXMatrixMultiplyTranspose(&viewProjMat, &viewMat, &projMat);
			STATEMANAGER.SetVertexShaderConstant(4, (const float*)(&viewProjMat), 4);

			// c8/c16: LightViewProj
			STATEMANAGER.SetVertexShaderConstant(8, (const float*)(&OutDoor.m_MatLightViewProj), 4);
			STATEMANAGER.SetVertexShaderConstant(16, (const float*)(&OutDoor.m_MatLightViewProj2), 4);

			// c29: SpecularMatrix (ha a VS1 kéri) - identity fallback
			D3DXMATRIX specMat;
			D3DXMatrixIdentity(&specMat);
			STATEMANAGER.SetVertexShaderConstant(29, (const float*)(&specMat), 4);

			// =========================
			// PS CONSTANTS (stabil / metin look)
			// =========================
			D3DMATERIAL9 material;
			STATEMANAGER.GetMaterial(&material);

			D3DLIGHT9 light;
			STATEMANAGER.GetLight(0, &light);

			// c0: MaterialDiffuse
			{
				D3DXVECTOR4 c0(material.Diffuse.r, material.Diffuse.g, material.Diffuse.b, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(0, (float*)&c0, 1);
			}

			// c1: LightDirection (normalized)
			D3DXVECTOR3 sunDir = OutDoor.current_v3SunPosition;
			if (D3DXVec3LengthSq(&sunDir) > 0.0001f) D3DXVec3Normalize(&sunDir, &sunDir);
			else sunDir = D3DXVECTOR3(0.0f, -1.0f, 0.0f);
			{
				D3DXVECTOR4 c1(sunDir.x, sunDir.y, sunDir.z, 0.0f);
				STATEMANAGER.SetPixelShaderConstant(1, (float*)&c1, 1);
			}

			// c2: LightDiffuse
			{
				D3DXVECTOR4 c2(light.Diffuse.r, light.Diffuse.g, light.Diffuse.b, light.Diffuse.a);
				STATEMANAGER.SetPixelShaderConstant(2, (float*)&c2, 1);
			}

			// c3: Ambient baseline (metin)
			{
				D3DXVECTOR4 c3(0.55f, 0.55f, 0.55f, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(3, (float*)&c3, 1);
			}

			// c4: CameraPos
			{
				D3DVECTOR eye = CCameraManager::instance().GetCurrentCamera()->GetEye();
				D3DXVECTOR4 c4(eye.x, eye.y, eye.z, 1.0f);
				STATEMANAGER.SetPixelShaderConstant(4, (float*)&c4, 1);
			}

			// c5: FogColor
			{
				DWORD fogColor = 0;
				STATEMANAGER.GetRenderState(D3DRS_FOGCOLOR, &fogColor);
				D3DXCOLOR fc(fogColor);
				D3DXVECTOR4 c5(fc.r, fc.g, fc.b, fc.a);
				STATEMANAGER.SetPixelShaderConstant(5, (float*)&c5, 1);
			}

			// c6: FogRange (DWORD->float ok)
			{
				DWORD fsDW = 0, feDW = 0;
				STATEMANAGER.GetRenderState(D3DRS_FOGSTART, &fsDW);
				STATEMANAGER.GetRenderState(D3DRS_FOGEND, &feDW);
				float fogStart = *(float*)&fsDW;
				float fogEnd = *(float*)&feDW;

				D3DXVECTOR4 c6(fogStart, fogEnd, 0.0f, 0.0f);
				STATEMANAGER.SetPixelShaderConstant(6, (float*)&c6, 1);
			}

			// c91/c92: PS1 spec control
			{
				D3DXVECTOR4 c91(0.5f, 0.5f, 0.0f, 0.0f);
				STATEMANAGER.SetPixelShaderConstant(91, (float*)&c91, 1);

				float c92 = 0.60f;
				STATEMANAGER.SetPixelShaderConstant(92, &c92, 1);
			}

			// =========================
			// Samplers (egységes!)
			// =========================
			// s1: specular spheremap
			STATEMANAGER.SetTexture(1, Frustum::Instance().specularTexture);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);

			// s3: local shadowmap
			if (OutDoor.m_lpCharacterShadowMapTexture4)
				STATEMANAGER.SetTexture(3, OutDoor.m_lpCharacterShadowMapTexture4);

			// ha a PS használja: s2 big shadowmap
			if (OutDoor.m_lpCharacterShadowMapTexture)
				STATEMANAGER.SetTexture(2, OutDoor.m_lpCharacterShadowMapTexture);
		}
	}
#endif // ANK_SYSTEM_GRAPHICS

	// =========================
	// RAJZOLÁS
	// =========================
	switch (m_iRenderMode)
	{
	case RENDER_MODE_NORMAL:
		BeginDiffuseRender(); RenderWithOneTexture(); EndDiffuseRender();
		BeginOpacityRender(); BlendRenderWithOneTexture(); EndOpacityRender();
		break;

	case RENDER_MODE_BLEND:
		if (m_fAlphaValue == 1.0f)
		{
			BeginDiffuseRender(); RenderWithOneTexture(); EndDiffuseRender();
			BeginOpacityRender(); BlendRenderWithOneTexture(); EndOpacityRender();
		}
		else if (m_fAlphaValue > 0.0f)
		{
			BeginBlendRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndBlendRender();
		}
		break;

	case RENDER_MODE_ADD:
		BeginAddRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndAddRender();
		break;

	case RENDER_MODE_MODULATE:
		BeginModulateRender(); RenderWithOneTexture(); BlendRenderWithOneTexture(); EndModulateRender();
		break;
	}

	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);

#if defined(ANK_SYSTEM_GRAPHICS)
	// =========================
	// CLEANUP: semmi ne szivárogjon át
	// =========================
	STATEMANAGER.SetVertexShader(nullptr);
	STATEMANAGER.SetPixelShader(nullptr);

	STATEMANAGER.SetTexture(0, nullptr);
	STATEMANAGER.SetTexture(1, nullptr);
	STATEMANAGER.SetTexture(2, nullptr);
	STATEMANAGER.SetTexture(3, nullptr);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(2, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	// restore legacy states
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, oldFogEnable);
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, oldLighting);
	STATEMANAGER.SetRenderState(D3DRS_SPECULARENABLE, oldSpecEnable);
#endif

	// material vissza
	kMtrl.Diffuse = D3DXCOLOR(0xffffffff);
	STATEMANAGER.SetMaterial(&kMtrl);

	// direction line (marad ahogy volt)
	if (ms_isDirLine)
	{
		D3DXVECTOR3 kD3DVt3Cur(m_x, m_y, m_z);

		D3DXVECTOR3 kD3DVt3LookDir(0.0f, -1.0f, 0.0f);
		D3DXMATRIX kD3DMatLook;
		D3DXMatrixRotationZ(&kD3DMatLook, D3DXToRadian(GetRotation()));
		D3DXVec3TransformCoord(&kD3DVt3LookDir, &kD3DVt3LookDir, &kD3DMatLook);
		D3DXVec3Scale(&kD3DVt3LookDir, &kD3DVt3LookDir, 200.0f);
		D3DXVec3Add(&kD3DVt3LookDir, &kD3DVt3LookDir, &kD3DVt3Cur);

		D3DXVECTOR3 kD3DVt3AdvDir(0.0f, -1.0f, 0.0f);
		D3DXMATRIX kD3DMatAdv;
		D3DXMatrixRotationZ(&kD3DMatAdv, D3DXToRadian(GetAdvancingRotation()));
		D3DXVec3TransformCoord(&kD3DVt3AdvDir, &kD3DVt3AdvDir, &kD3DMatAdv);
		D3DXVec3Scale(&kD3DVt3AdvDir, &kD3DVt3AdvDir, 200.0f);
		D3DXVec3Add(&kD3DVt3AdvDir, &kD3DVt3AdvDir, &kD3DVt3Cur);

		static CScreen s_kScreen;

		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
#if defined(DIRECTX9)
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
#else
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
#endif
		STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, FALSE);
#if defined(DIRECTX9)
		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);
#else
		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
#endif
		s_kScreen.SetDiffuseColor(1.0f, 1.0f, 0.0f);
		s_kScreen.RenderLine3d(kD3DVt3Cur.x, kD3DVt3Cur.y, kD3DVt3Cur.z,
			kD3DVt3AdvDir.x, kD3DVt3AdvDir.y, kD3DVt3AdvDir.z);

		s_kScreen.SetDiffuseColor(0.0f, 1.0f, 1.0f);
		s_kScreen.RenderLine3d(kD3DVt3Cur.x, kD3DVt3Cur.y, kD3DVt3Cur.z,
			kD3DVt3LookDir.x, kD3DVt3LookDir.y, kD3DVt3LookDir.z);

		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);
		STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);

		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
		STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAOP);

#if defined(DIRECTX9)
		STATEMANAGER.RestoreFVF();
#else
		STATEMANAGER.RestoreVertexShader();
#endif
	}
}*/

void CActorInstance::BeginDiffuseRender()
{
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);

	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

void CActorInstance::EndDiffuseRender()
{
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
}

void CActorInstance::BeginOpacityRender()
{
	STATEMANAGER.SaveRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHAREF, 0);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
}

void CActorInstance::EndOpacityRender()
{
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHATESTENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHAREF);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHAFUNC);
}

void CActorInstance::BeginBlendRender()
{
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
#ifndef DIRECTX9
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
#endif

	STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, D3DXCOLOR(1.0f, 1.0f, 1.0f, m_fAlphaValue));
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
}

void CActorInstance::EndBlendRender()
{
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
}

void CActorInstance::BeginAddRender()
{
	STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, m_AddColor);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

void CActorInstance::EndAddRender()
{
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
}

void CActorInstance::RestoreRenderMode()
{
	// NOTE : This is temporary code. I wanna convert this code to that restore the mode to
	//        model's default setting which had has as like specular or normal. - [levites]
	m_iRenderMode = RENDER_MODE_NORMAL;
	if (m_kBlendAlpha.m_isBlending)
	{
		m_kBlendAlpha.m_iOldRenderMode = m_iRenderMode;
	}
}

void CActorInstance::SetAddRenderMode()
{
	m_iRenderMode = RENDER_MODE_ADD;
	if (m_kBlendAlpha.m_isBlending)
	{
		m_kBlendAlpha.m_iOldRenderMode = m_iRenderMode;
	}
}

void CActorInstance::SetRenderMode(int iRenderMode)
{
	m_iRenderMode = iRenderMode;
	if (m_kBlendAlpha.m_isBlending)
	{
		m_kBlendAlpha.m_iOldRenderMode = iRenderMode;
	}
}

void CActorInstance::SetAddColor(const D3DXCOLOR& c_rColor)
{
	m_AddColor = c_rColor;
	m_AddColor.a = 1.0f;
}

void CActorInstance::BeginModulateRender()
{
	STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, m_AddColor);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

void CActorInstance::EndModulateRender()
{
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
}

void CActorInstance::SetModulateRenderMode()
{
	m_iRenderMode = RENDER_MODE_MODULATE;
	if (m_kBlendAlpha.m_isBlending)
	{
		m_kBlendAlpha.m_iOldRenderMode = m_iRenderMode;
	}
}

void CActorInstance::RenderCollisionData()
{
	static CScreen s_Screen;

	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	if (m_pAttributeInstance)
	{
		for (DWORD col = 0; col < GetCollisionInstanceCount(); ++col)
		{
			CBaseCollisionInstance* pInstance = GetCollisionInstanceData(col);
			pInstance->Render();
		}
	}

	STATEMANAGER.SetRenderState(D3DRS_ZENABLE, FALSE);
	s_Screen.SetColorOperation();
	s_Screen.SetDiffuseColor(1.0f, 0.0f, 0.0f);
	TCollisionPointInstanceList::iterator itor;
	/*itor = m_AttackingPointInstanceList.begin();
	for (; itor != m_AttackingPointInstanceList.end(); ++itor)
	{
		const TCollisionPointInstance & c_rInstance = *itor;
		for (DWORD i = 0; i < c_rInstance.SphereInstanceVector.size(); ++i)
		{
			const CDynamicSphereInstance & c_rSphereInstance = c_rInstance.SphereInstanceVector[i];
			s_Screen.RenderCircle3d(c_rSphereInstance.v3Position.x,
									c_rSphereInstance.v3Position.y,
									c_rSphereInstance.v3Position.z,
									c_rSphereInstance.fRadius);
		}
	}*/
	s_Screen.SetDiffuseColor(1.0f, (isShow()) ? 1.0f : 0.0f, 0.0f);
	D3DXVECTOR3 center;
	float r;
	GetBoundingSphere(center, r);
	s_Screen.RenderCircle3d(center.x, center.y, center.z, r);

	s_Screen.SetDiffuseColor(0.0f, 0.0f, 1.0f);
	itor = m_DefendingPointInstanceList.begin();
	for (; itor != m_DefendingPointInstanceList.end(); ++itor)
	{
		const TCollisionPointInstance& c_rInstance = *itor;
		for (DWORD i = 0; i < c_rInstance.SphereInstanceVector.size(); ++i)
		{
			const CDynamicSphereInstance& c_rSphereInstance = c_rInstance.SphereInstanceVector[i];
			s_Screen.RenderCircle3d(c_rSphereInstance.v3Position.x,
				c_rSphereInstance.v3Position.y,
				c_rSphereInstance.v3Position.z,
				c_rSphereInstance.fRadius);
		}
	}

	s_Screen.SetDiffuseColor(0.0f, 1.0f, 0.0f);
	itor = m_BodyPointInstanceList.begin();
	for (; itor != m_BodyPointInstanceList.end(); ++itor)
	{
		const TCollisionPointInstance& c_rInstance = *itor;
		for (DWORD i = 0; i < c_rInstance.SphereInstanceVector.size(); ++i)
		{
			const CDynamicSphereInstance& c_rSphereInstance = c_rInstance.SphereInstanceVector[i];
			s_Screen.RenderCircle3d(c_rSphereInstance.v3Position.x,
				c_rSphereInstance.v3Position.y,
				c_rSphereInstance.v3Position.z,
				c_rSphereInstance.fRadius);
		}
	}

	s_Screen.SetDiffuseColor(1.0f, 0.0f, 0.0f);
	//	if (m_SplashArea.fDisappearingTime > GetLocalTime())
	{
		CDynamicSphereInstanceVector::iterator itor = m_kSplashArea.SphereInstanceVector.begin();
		for (; itor != m_kSplashArea.SphereInstanceVector.end(); ++itor)
		{
			const CDynamicSphereInstance& c_rInstance = *itor;
			s_Screen.RenderCircle3d(c_rInstance.v3Position.x,
				c_rInstance.v3Position.y,
				c_rInstance.v3Position.z,
				c_rInstance.fRadius);
		}
	}

	STATEMANAGER.SetRenderState(D3DRS_ZENABLE, TRUE);
	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);
}

#if defined(ANK_SYSTEM_GRAPHICS)
void CActorInstance::RenderToShadowMap()
{
	if (m_fAlphaValue > 0.01)
	{
		CGraphicThingInstance::RenderToShadowMap();
	}

	if (m_pkHorse)
		m_pkHorse->RenderToShadowMap();
}
#else
void CActorInstance::RenderToShadowMap()
{
	if (RENDER_MODE_BLEND == m_iRenderMode)
		if (GetAlphaValue() < 0.5f)
			return;

	CGraphicThingInstance::RenderToShadowMap();

	if (m_pkHorse)
		m_pkHorse->RenderToShadowMap();
}
#endif
