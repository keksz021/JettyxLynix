//#define USE_FOX_FS
//#define ENABLE_CRYPTION

#define ENABLE_SASH_SYSTEM			// Pánt rendszer. (Abszorvácios)
#define ENABLE_COSTUME_WEAPON_SYSTEM	// Kosztüm fegyver
#define ENABLE_MULTISHOP			// Bármivel lehet vásárolni az npck boltjából.
#define WJ_SPLIT_INVENTORY_SYSTEM	// Speciális inventory (K-betû) full fixált
#define LOCALE_SERVICE_SINGAPORE			// ½Ì°¡Æú
#define ENABLE_COSTUME_SYSTEM		// Kosztüm system
#define ENABLE_ENERGY_SYSTEM		// Energia
#define ENABLE_DRAGON_SOUL_SYSTEM	// Szar system (Allkímia.)
#define ENABLE_NEW_EQUIPMENT_SYSTEM	// Belt system
#define ENABLE_SEND_TARGET_INFO		// Mob drop infó (?)
#define WJ_SHOW_MOB_INFO			// Mob drop infó (?)
#define ENABLE_LOCALIZATION_SYSTEM	// Lokalizációs system el tudod menteni az adatod.. (Visszaállítótekercs feeling)
#define ENABLE_NEW_EXCHANGE_WINDOW	// Módosított kereskedõ ablak
#define ENABLE_SHOW_CHEST_DROP		// Láda drop nézegetõ
//#define ENABLE_EMO_TEXTLINE			// Karakterek képe jelzés a kasztokhoz megfelelõen tárgyaknál.
#define ENABLE_GRAPHIC_MASK			// Gyengébb gépekhez Beállítások menüben.
//#define ENABLE_SHOW_NIGHT_SYSTEM  // Kliens beállításokba lehet váltani nappal/éjszaka
#define ENABLE_AFFECT_POLYMORPH_REMOVE			// Átváltozás eltávolítás
#define ENABLE_REFINE_RENEWAL					// Bõvített Cucc húzás
///#define METIN2HIZMET_HACKSHIELD				// Régi Hackshield ~Exodus
#define ENABLE_AFFECT_BUFF_REMOVE				// Buff skillek eltávolítása 
#define __KGO_ACP_PROTECTION__					// Kliens hack védelem
#define LINK_IN_CHAT							// cset linkelés
#define ENABLE_DISCORD_RPC						// Discordhoz a szar...
#define ENABLE_SHINING_SYSTEM					// sanii féle shining system (fegyverre és kosztüm fegyverre fixálva)
#define ENABLE_HIDE_COSTUME_SYSTEM				// Kosztüm eltüntetés rendszer(Pánt,fegyver,többi)
#define ENABLE_HIDE_COSTUME_SYSTEM_SASH			// Kosztüm eltüntetés rendszer(Pánt,fegyver,többi)
#define ENABLE_HIDE_COSTUME_SYSTEM_WEAPON_COSTUME		// Kosztüm eltüntetés rendszer(Pánt,fegyver,többi)
#define CUBE_RELOAD_FIX							// Craftmenü rendszer fix mûködése 1x /reload c 1x /reload cube
#define __EXTENDED_SAFEBOX__					//Bõvített raktár
#define ENABLE_VIEW_TARGET_PLAYER_HP			// HP Bár módosítása játékosok (Számokkal)
#define ENABLE_VIEW_TARGET_DECIMAL_HP			// HP Bár módosítása (Számokkal)
#define ENABLE_DOG_MODE							// Minden mob Vadkutya
#define UCAN_ADAM								// Repülés rendszer
#define AHMET_BOT_KONTROL_SYSTEM				// Bot system
#define BYKATIL199_ITEM_SLOT_EFFECT

#define ENABLE_FIX_MOBS_LAG
#if defined(ENABLE_FIX_MOBS_LAG)
	// -> The define ENABLE_FIX_MOBS_LAG have problems in device reseting.
	// -> With this new define all this problems are fixed.
#define FIX_MOBS_LAG_FIX
#endif

#define ENABLE_REFINE_RENEWALL
//#define ENABLE_RENDERING_ONLY_IN_AREA					// Effect lagg fix

/* JELENLEG NEM KELL!!
#define ENABLE_EFFECT_DAMAGE_CRITICAL_AND_PENETRATE
#define ENABLE_EFFECT_TARGET_CRITICAL_AND_PENETRATE
#define ENABLE_EFFECT_DAMAGE_CRITICAL
#define ENABLE_EFFECT_TARGET_CRITICAL
#define ENABLE_EFFECT_DAMAGE_PENETRATE
#define ENABLE_EFFECT_TARGET_PENETRATE
#define ENABLE_EFFECT_DAMAGE_POISON
#define ENABLE_EFFECT_DAMAGE_FIRE
#define ENABLE_EFFECT_DAMAGE_BLEEDING
*/ //JELENLEG NEM KELL !! 


#define THANOS_GLOVE //Thanosz varacskos lila fasza
#define TRADEHOUSE	// Új Keriház (Scriptman-AKA NextOldstyle Norbi merõkanállal egye a gecimet)
#define ENABLE_WHEEL_OF_FORTUNE

#define ENABLE_CUBE_RENEWAL_WORLDARD

#define __SKILL_TREE__
#define ENABLE_HIGHLIGHT_SYSTEM

#define ENABLE_EXTENDED_BATTLE_PASS
#define ENABLE_EXP_BOTTLE_FEATURE
#define ENABLE_ENTITY_PRELOADING
#define __RENEWAL_NOTICE__			//Új Notice ablak
#define __BL_LEVEL_FIX__			//Real level kijelzés
#define ENABLE_PLAYER_PIN_SYSTEM // Player PIN Code
#define ENABLE_SWITCHBOT		// Új Switchbot
#define NUBIRUS2_SHIELD			//Hackshield
#define u1x					// Ingame Ranglista
#define UJ_SEBZES_VEGTELEN
#define ENABLE_PREMIUM_MEMBERS		//Prémium tagság
#define RENEWAL_PICKUP_AFFECT		//Auto-Pickup
#define ENABLE_EVENT_MANAGER		//Event naptár
#define ENABLE_EXTENDED_BLEND		//Örökös potik
#define ENABLE_MOVE_CHANNEL			//Ingame Ch VÁLTÓ
#define WJ_NEW_DROP_DIALOG			// Új Drop dialog
#define ENABLE_CPP_PSM
#define ENABLE_RENDER_TARGET
#define ENABLE_DUNGEON_INFO_SYSTEM

#define ELIXIR_SYSTEM			//Elixir Kobra system
#define ENABLE_NEW_PASSIVE_SKILL 
#define ENABLE_SELECT_SAFEBOX
#define ENABLE_CHATTING_WINDOW_RENEWAL

// Új sebzés kiírás
#define DOTTED_DMG
#ifdef DOTTED_DMG
#define USE_M_K	//exmp: 6.581.267.974 > 6T581M267K974
#endif
#define ENABLE_METIN_QUEUE
//FIXEK\\

#define FIX_UNHANDLED_EMPTY_TEXTURESET
#define FIX_PLAYERS_LOAD
#define ENABLE_CLIENT_MEMORY_LEAK_AND_CPU_USAGE_FIX
#define ENABLE_SOME_FIXES
#define FIX_CONNECT 
#define ENABLE_TRANSPARENT_MOB
#define DYNAMIC_SHADOW_FIX
#define SHADOW_DISTANCE_MULTIPLIER 4
#define SHADOW_TEXTURE_MULTIPLIER 2
//#define ENABLE_DISCORD_ERROR_WEBHOOK

#define ENABLE_HEAVY_EFFECT_FIX
#define ENABLE_BOSS_FALL_FIX
#define ENABLE_EFFECT_LOOP_FIX
#define ENABLE_REFRESH_CONTROL
#define ENABLE_CLIENT_OPTIMISATION
#define ENABLE_FPS_SYSTEM_LIMIT_REWORK
#define ENABLE_NEW_DISTANCE_CALC
#define ENABLE_GLOBAL_SCALE			
#define ENABLE_GLOBAL_SCALE_TEXTAIL
#define FIX_ANISOTROPIC_FILTERING


#define DIRECTX9													//Sistema [Directx9] Oficial.
#if defined(DIRECTX9)											//Sistema [Directx9] Oficial.
#define D3DLIGHT8					D3DLIGHT9					//Sistema [Directx9] Oficial.
#define D3DMATERIAL8				D3DMATERIAL9				//Sistema [Directx9] Oficial.
#define IDirect3DVertexBuffer8		IDirect3DVertexBuffer9		//Sistema [Directx9] Oficial.
#define LPDIRECT3DTEXTURE8			LPDIRECT3DTEXTURE9			//Sistema [Directx9] Oficial.
#define LPDIRECT3DSURFACE8			LPDIRECT3DSURFACE9			//Sistema [Directx9] Oficial.
#define D3DVIEWPORT8				D3DVIEWPORT9				//Sistema [Directx9] Oficial.
#define LPDIRECT3DDEVICE8			LPDIRECT3DDEVICE9			//Sistema [Directx9] Oficial.
#define LPDIRECT3DVERTEXBUFFER8		LPDIRECT3DVERTEXBUFFER9		//Sistema [Directx9] Oficial.
#define LPDIRECT3DINDEXBUFFER8		LPDIRECT3DINDEXBUFFER9		//Sistema [Directx9] Oficial.
#define DXLOCKTYPE					(void**)					//Sistema [Directx9] Oficial.
#define D3DVERTEXELEMENT8			D3DVERTEXELEMENT9			//Sistema [Directx9] Oficial.
#define LPDIRECT3DBASETEXTURE8		LPDIRECT3DBASETEXTURE9		//Sistema [Directx9] Oficial.
#define LPDIRECT3DPIXELSHADER8		LPDIRECT3DPIXELSHADER9		//Sistema [Directx9] Oficial.
#define D3DADAPTER_IDENTIFIER8		D3DADAPTER_IDENTIFIER9		//Sistema [Directx9] Oficial.
#define IDirect3D8					IDirect3D9					//Sistema [Directx9] Oficial.
#define IDirect3DDevice8			IDirect3DDevice9			//Sistema [Directx9] Oficial.
#define D3DCAPS8					D3DCAPS9					//Sistema [Directx9] Oficial.
#define LPDIRECT3D8					LPDIRECT3D9					//Sistema [Directx9] Oficial.
#define D3DCAPS2_CANRENDERWINDOWED	DDCAPS2_CANRENDERWINDOWED	//Sistema [Directx9] Oficial.
#define IDirect3DTexture8			IDirect3DTexture9			//Sistema [Directx9] Oficial.
#define Direct3DCreate8				Direct3DCreate9				//Sistema [Directx9] Oficial.
#define IDirect3DSurface8			IDirect3DSurface9			//Sistema [Directx9] Oficial.
#else
#define DXLOCKTYPE					(BYTE**)					//Sistema [Directx9] Oficial.
#endif
#define ENABLE_ADVANCED_GAME_OPTIONS
#define ANK_SYSTEM_GRAPHICS
#ifdef ANK_SYSTEM_GRAPHICS
#define ANKIRA_TRANSPARENCY_BUILDING_FIX
#define ANKIRA_IMPROVE_ENTITY_FREEZE
//#define ANKIRA_BLOOD_EFFECT
#define ANKIRA_GPU_LEAF_PLACEMENT
#define ANKIRA_GPU_TREE_WIND
#define ANKIRA_TREE_DYNAMIC_LIGHT
//#define ANKIRA_DEATH_CAMERA
#define ANKIRA_WATER_REFLECTION
//#define ANKIRA_UNDERWATER_CAMERA
#define ANKIRA_SHARPNESS
#define ANKIRA_DYNAMIC_LIGHT
#define ANKIRA_SPECULAR
#define ANKIRA_ENVIRONMENT_EFFECT_OPTION
//#define ANKIRA_GRAPHICS_SOUND
//#define ENABLE_CPP_PSM		// PlayerSettingsModule Client'e Tasima Modulu (Fast Loading)
#endif

#define __BL_CLIP_MASK__