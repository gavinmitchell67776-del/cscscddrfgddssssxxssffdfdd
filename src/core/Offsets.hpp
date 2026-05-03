#pragma once
#include <cstdint>

// Generated from a2x/cs2-dumper output (2026-04-30)
namespace offsets {
    // client.dll exports
    constexpr uintptr_t dwEntityList            = 0x24D1DF0;
    constexpr uintptr_t dwLocalPlayerPawn       = 0x2057720;
    constexpr uintptr_t dwLocalPlayerController = 0x230B5D0;
    constexpr uintptr_t dwViewMatrix            = 0x2331B30;
    constexpr uintptr_t dwViewAngles            = 0x2341488;
    constexpr uintptr_t dwGlobalVars            = 0x204C5D8;
    constexpr uintptr_t dwGameRules             = 0x232BFB8;
    constexpr uintptr_t dwPlantedC4             = 0x2339AC8;
    constexpr uintptr_t dwForceJump             = 0x2050EA0;  // jump button

    // C_BaseEntity
    constexpr uint32_t m_iHealth         = 0x34C;
    constexpr uint32_t m_iTeamNum        = 0x3EB;
    constexpr uint32_t m_lifeState       = 0x354;
    constexpr uint32_t m_fFlags          = 0x3F8;
    constexpr uint32_t m_pGameSceneNode  = 0x330;

    // C_BasePlayerPawn
    constexpr uint32_t m_pWeaponServices = 0x11E0;
    constexpr uint32_t m_pCameraServices = 0x1218;
    constexpr uint32_t m_vOldOrigin      = 0x1390;

    // C_CSPlayerPawn
    constexpr uint32_t m_iIDEntIndex     = 0x343C;
    constexpr uint32_t m_iShotsFired     = 0x1C64;
    constexpr uint32_t m_vecCsViewPunchAngle = 0x48;   // on CPlayer_CameraServices

    // CSkeletonInstance / CModelState
    constexpr uint32_t m_modelState      = 0x150;
    constexpr uint32_t m_pBoneArray      = 0x1D0;     // relative to sceneNode

    // CPlayer_WeaponServices
    constexpr uint32_t m_hMyWeapons      = 0x48;
    constexpr uint32_t m_hActiveWeapon   = 0x60;

    // C_EconEntity / C_AttributeContainer / C_EconItemView
    constexpr uint32_t m_AttributeManager        = 0x1180;
    constexpr uint32_t m_Item                    = 0x50;
    constexpr uint32_t m_iItemDefinitionIndex    = 0x1BA;
    constexpr uint32_t m_iEntityQuality          = 0x1BC;
    constexpr uint32_t m_iItemIDLow              = 0x1D4;
    constexpr uint32_t m_iItemIDHigh             = 0x1D0;
    constexpr uint32_t m_szCustomName            = 0x2F8;

    // Fallbacks now on C_EconEntity (the weapon itself, NOT m_Item)
    constexpr uint32_t m_nFallbackPaintKit       = 0x1658;
    constexpr uint32_t m_nFallbackSeed           = 0x165C;
    constexpr uint32_t m_flFallbackWear          = 0x1660;
    constexpr uint32_t m_nFallbackStatTrak       = 0x1664;

    // CCSPlayerController
    constexpr uint32_t m_hPlayerPawn = 0x904;
}