#ifndef OFFSETS_H
#define OFFSETS_H

#include <cstdint>

// ═══════════════════════════════════════════════════════════
//  BlazeXiters — OB54 64-Bit ARM64 Offsets
//  Source: OB54 MAX DUMP.cs | Image: Assembly-CSharp.dll
//  Architecture: ARM64
// ═══════════════════════════════════════════════════════════

namespace Offsets {

    // ════════════════════════════════════════════════
    //  InitBase — Anti-Ban / Anti-Cheat
    // ════════════════════════════════════════════════
    namespace InitBase {
        constexpr uintptr_t Address              = 0xA986E9C;
    }

    // ════════════════════════════════════════════════
    //  AttackableEntity — COW.GamePlay.AttackableEntity
    // ════════════════════════════════════════════════
    namespace AttackableEntity {
        // Methods (OB54 updated RVAs)
        constexpr uintptr_t get_IsDead              = 0x703A028;
        constexpr uintptr_t set_IsDead              = 0x703A070;
        constexpr uintptr_t GetAttackableCenterWS   = 0x703A0F8;
        constexpr uintptr_t GetAttackableRadius     = 0x703A15C;
        constexpr uintptr_t GetHitDamagePos         = 0x703A1B0;
        constexpr uintptr_t NeedAssist              = 0x703A21C;
        constexpr uintptr_t CanAssistByWeapon       = 0x703A26C;
        constexpr uintptr_t IsSameTeamWithPlayerID  = 0x703A2D0;
        constexpr uintptr_t get_LockedAimingCollider = 0x703A354;
        constexpr uintptr_t set_LockedAimingCollider = 0x703A35C;
        constexpr uintptr_t TakeDamage              = 0x703A364;
        constexpr uintptr_t TakeHealing             = 0x703A3E8;
        constexpr uintptr_t IsVisible               = 0x703A450;
        constexpr uintptr_t IsStreamerVisible        = 0x703A548;
        constexpr uintptr_t get_CanBeLockedByAimAssist = 0x703A9C8;

        // Field offsets
        constexpr uintptr_t Field_IsDead            = 0x7C;
        constexpr uintptr_t Field_LockedAimingCollider = 0x80;
    }

    // ════════════════════════════════════════════════
    //  Player — COW.GamePlay.Player
    // ════════════════════════════════════════════════
    namespace Player {
        // Methods (OB54 updated RVAs)
        constexpr uintptr_t get_UserID              = 0x7079668;
        constexpr uintptr_t GetShowUserID           = 0x70796B0;
        constexpr uintptr_t get_PlayerID            = 0x7050F4C;
        constexpr uintptr_t get_ServiceGroupID      = 0x7079804;
        constexpr uintptr_t get_TeamIndex           = 0x7079998;
        constexpr uintptr_t set_TeamIndex           = 0x70799A0;
        constexpr uintptr_t get_KillerPlayerID      = 0x70799BC;
        constexpr uintptr_t get_NickName            = 0x7079AE4;
        constexpr uintptr_t get_FixedNickNameWithAlias = 0x7079B90;
        constexpr uintptr_t get_GroupName            = 0x70799E8;
        constexpr uintptr_t get_IsDoingAction       = 0x707A1C0;
        constexpr uintptr_t get_HasVest             = 0x707A354;
        constexpr uintptr_t get_HasHelmet           = 0x707A424;
        constexpr uintptr_t get_IsReady             = 0x707A69C;
        constexpr uintptr_t get_CharacterController = 0x707A5F4;
        constexpr uintptr_t GetAttackableCenterWS   = 0x7078E4C;
        constexpr uintptr_t GetAttackableRadius     = 0x7079534;
        constexpr uintptr_t GetRuntimeMainCameraTransform = 0x7078D1C;
        constexpr uintptr_t get_IsSamoAI            = 0x7079774;

        // Field offsets (OB54 updated)
        constexpr uintptr_t Field_IsFrozenKnockDown = 0xA8;
        constexpr uintptr_t Field_JumpCount         = 0x1F4;
        constexpr uintptr_t Field_PhysicalCCT       = 0x200;
        constexpr uintptr_t Field_InventoryMap3P    = 0x220;
        constexpr uintptr_t Field_isInZeppelin      = 0x284;
        constexpr uintptr_t Field_UseAimForwardAsForward = 0x2C4;
        constexpr uintptr_t Field_MainCameraTransform = 0x388;
        constexpr uintptr_t Field_IsCadet           = 0x3A0;
        constexpr uintptr_t Field_PlayerID          = 0x3A8;
        constexpr uintptr_t Field_TeamModeID        = 0x3D4;
        constexpr uintptr_t Field_OriginalNickName  = 0x438;
        constexpr uintptr_t Field_IsClientBot       = 0x440;
        constexpr uintptr_t Field_Speed             = 0x500;
        constexpr uintptr_t Field_m_AimAssist       = 0x5D8;
        constexpr uintptr_t Field_m_AimAssistIceWall = 0x5E0;
        constexpr uintptr_t Field_m_GetInVehicle    = 0x498;
        constexpr uintptr_t Field_IsSkillActive     = 0xA78;
        constexpr uintptr_t Field_m_TransformObject = 0x11E8;
    }

    // ════════════════════════════════════════════════
    //  Bone System — ITransformNode fields on Player
    // ════════════════════════════════════════════════
    namespace Bones {
        constexpr uintptr_t Head                = 0x638;
        constexpr uintptr_t Neck                = 0x640;
        constexpr uintptr_t Chest               = 0x648;
        constexpr uintptr_t Hips                = 0x650;
        constexpr uintptr_t LeftArm             = 0x658;
        constexpr uintptr_t LeftForeArm         = 0x660;
        constexpr uintptr_t RightArm            = 0x668;
        constexpr uintptr_t RightForeArm        = 0x670;
        constexpr uintptr_t LeftUpLeg           = 0x678;
        constexpr uintptr_t LeftLeg             = 0x680;
        constexpr uintptr_t RightUpLeg          = 0x688;
        constexpr uintptr_t RightLeg            = 0x690;
        constexpr uintptr_t Spine               = 0x698;
        constexpr uintptr_t Root                = 0x6A0;
        constexpr uintptr_t Extra14             = 0x6A8;
        constexpr uintptr_t Extra15             = 0x6B0;
        constexpr uintptr_t Extra16             = 0x6B8;
        constexpr uintptr_t Extra17             = 0x6C0;
        constexpr uintptr_t Extra18             = 0x6C8;
        constexpr uintptr_t Extra19             = 0x6D0;

        // FollowCamera on Player
        constexpr uintptr_t FollowCamera        = 0x630;

        // Body collider on Player
        constexpr uintptr_t BodyCollider        = 0x6D8;

        // Legacy fields preserved
        constexpr uintptr_t Field_m_Bones       = 0x50;
        constexpr uintptr_t Field_AnimationBaseSpeed = 0x4C;
    }

    // ════════════════════════════════════════════════
    //  HitPart Enum
    // ════════════════════════════════════════════════
    namespace HitPart {
        constexpr int Head          = 0;
        constexpr int Neck          = 1;
        constexpr int Chest         = 2;
        constexpr int Hips          = 3;
        constexpr int LeftArm       = 4;
        constexpr int LeftForeArm   = 5;
        constexpr int RightArm      = 6;
        constexpr int RightForeArm  = 7;
        constexpr int LeftUpLeg     = 8;
        constexpr int LeftLeg       = 9;
        constexpr int RightUpLeg    = 10;
        constexpr int RightLeg      = 11;
        constexpr int None          = 20;
    }

    // ════════════════════════════════════════════════
    //  Aim Assist / Aimbot
    // ════════════════════════════════════════════════
    namespace AimAssist {
        constexpr uintptr_t AimAssistDistance        = 0x28;
        constexpr uintptr_t AimAssistCenterOffset    = 0x2C;
        // OB53 legacy — verify for OB54
        constexpr uintptr_t get_AimAssistDistance    = 0x7E43F74;
        constexpr uintptr_t set_AimAssistDistance    = 0x7E43F7C;
    }

    // ════════════════════════════════════════════════
    //  Crosshair / Drag Headshot
    // ════════════════════════════════════════════════
    namespace Crosshair {
        // Methods (OB53 legacy — verify for OB54)
        constexpr uintptr_t OnUIInit                = 0x4910C78;
        constexpr uintptr_t FrameTick               = 0x49155EC;
        constexpr uintptr_t Update                  = 0x491E644;
        constexpr uintptr_t ChangeColor             = 0x491B63C;
        constexpr uintptr_t OnUpdateAimTraceClosePos = 0x49239F0;
        constexpr uintptr_t CheckIsWallPenetratable = 0x491DCE0;
        constexpr uintptr_t GetTraceDirection       = 0x491E424;
        constexpr uintptr_t LocalPlayerHitEffect_HS = 0x4921BB8;
        constexpr uintptr_t LocalPlayerHitEffect    = 0x4921DA8;
        constexpr uintptr_t OnLocalPlayerHitOthers  = 0x49225CC;
        constexpr uintptr_t OnLocalPlayerKillOthers = 0x4922C0C;
        constexpr uintptr_t OnSightingStateChanged  = 0x491E7F4;

        // Field offsets
        constexpr uintptr_t Field_m_View            = 0x98;
        constexpr uintptr_t Field_m_OriginPos       = 0xEC;
        constexpr uintptr_t Field_m_HitHintIsHeadShot = 0x118;
        constexpr uintptr_t Field_m_CurAimType      = 0x14C;
        constexpr uintptr_t Field_m_IsFiring        = 0x17A;
        constexpr uintptr_t Field_m_AimCenterMap    = 0x180;
        constexpr uintptr_t Field_m_AimMap          = 0x188;
        constexpr uintptr_t Field_m_LastAimTargetPlayerID = 0x200;

        // UIInGameScene crosshair controller offsets (OB54)
        constexpr uintptr_t Scene_CrossHairCtrl     = 0x6A8;
        constexpr uintptr_t Scene_CrosshairOBCtrl   = 0x6B0;
    }

    // ════════════════════════════════════════════════
    //  Camera & World-to-Screen
    // ════════════════════════════════════════════════
    namespace Camera {
        constexpr uintptr_t Field_m_Camera          = 0x88;
        constexpr uintptr_t Field_enableRotation    = 0x20;
        constexpr uintptr_t Field_rotationSensitivityX = 0x24;
        constexpr uintptr_t Field_rotationSensitivityY = 0x28;
        constexpr uintptr_t Field_zoomSensitivity   = 0x50;
        constexpr uintptr_t Field_minFOV            = 0x60;
        constexpr uintptr_t Field_maxFOV            = 0x64;

        constexpr uintptr_t SetRotationSensitivityX = 0x5073EF8;
        constexpr uintptr_t SetRotationSensitivityY = 0x5073F08;
        constexpr uintptr_t SetRotationSensitivity  = 0x5073F18;
        constexpr uintptr_t LookAtPosition          = 0x507421C;
        constexpr uintptr_t LookAtTarget            = 0x5074564;

        // OB54 FollowCamera offsets
        constexpr uintptr_t FollowCamera_Camera     = 0xB8;
        constexpr uintptr_t Scene_MainCamera        = 0x30;
    }

    // ════════════════════════════════════════════════
    //  DamageInfo — GLLLEDKLLDA (OB54)
    // ════════════════════════════════════════════════
    namespace DamageInfo {
        constexpr uintptr_t Field_DamageValue       = 0x10;
        constexpr uintptr_t Field_DamageType        = 0x14;
        constexpr uintptr_t Field_AttackerPlayerID  = 0x28;
        constexpr uintptr_t Field_WeaponRef         = 0x40;
        constexpr uintptr_t Field_WeaponDataID      = 0x48;
        constexpr uintptr_t Field_HitPosition       = 0x4C;
        constexpr uintptr_t Field_HitDirection      = 0x58;
        constexpr uintptr_t Field_HitNormal         = 0x64;
        constexpr uintptr_t Field_HitPartFlags      = 0x70;
        constexpr uintptr_t Field_IsHeadshot        = 0x72;
        constexpr uintptr_t Field_ExtraParam        = 0x74;

        // Static methods (OB53 legacy — verify for OB54)
        constexpr uintptr_t CalcDamageToPlayer      = 0x7037328;
        constexpr uintptr_t CalcDamageToEntity      = 0x70374C4;
        constexpr uintptr_t Constructor             = 0x703A970;
    }

    // ════════════════════════════════════════════════
    //  Weapon Dynamic Info — MKFEKBKJCKE
    // ════════════════════════════════════════════════
    namespace WeaponDynamic {
        constexpr uintptr_t Field_Spread            = 0x10;
        constexpr uintptr_t Field_WeaponState       = 0x14;
        constexpr uintptr_t Field_Recoil            = 0x1C;
        constexpr uintptr_t Field_RecoilRecovery    = 0x20;
        constexpr uintptr_t Field_SpreadFactor      = 0x24;
        constexpr uintptr_t Field_SpreadMultiplier  = 0x28;
        constexpr uintptr_t Field_AccuracyParam     = 0x2C;
        constexpr uintptr_t Field_AimSway           = 0x30;
        constexpr uintptr_t Field_MovementPenalty   = 0x34;
        constexpr uintptr_t Field_FireIntervalMod   = 0x38;
        constexpr uintptr_t Constructor             = 0x6B8831C;
    }

    // ════════════════════════════════════════════════
    //  Fog / Visibility
    // ════════════════════════════════════════════════
    namespace Fog {
        constexpr uintptr_t Field_fogStartDistance  = 0x44;
        constexpr uintptr_t Field_fogEndDistance    = 0x48;
        constexpr uintptr_t Field_fogEnable         = 0x4D;
        constexpr uintptr_t Field_fogMode           = 0x50;
        constexpr uintptr_t Field_fogDensity        = 0x54;
        constexpr uintptr_t Field_defaultFogStart   = 0xEC;
        constexpr uintptr_t Field_defaultFogEnd     = 0xF0;

        constexpr uintptr_t Field_needFog           = 0x20;
        constexpr uintptr_t Field_doWeHaveFogInScene = 0x21;
    }

    // ════════════════════════════════════════════════
    //  Speed / Movement
    // ════════════════════════════════════════════════
    namespace Movement {
        constexpr uintptr_t Field_moveSpeedScale    = 0x20;
        constexpr uintptr_t Field_PlayerSpeed       = 0x500;  // Player.Speed field
    }

    // ════════════════════════════════════════════════
    //  Guest / Account — Brutal Guest
    // ════════════════════════════════════════════════
    namespace Account {
        constexpr uintptr_t OnBtnGuestLogin         = 0x4EC4210;
        constexpr uintptr_t ProcessGuestRestore     = 0x4EC431C;
        constexpr uintptr_t GuestLogin              = 0x4EC45E8;
        constexpr uintptr_t OnConfirmDeleteGuest    = 0x431E04C;
        constexpr uintptr_t AutoLogin               = 0x4EC3AA8;
    }

    // ════════════════════════════════════════════════
    //  Teleport / SafeZone
    // ════════════════════════════════════════════════
    namespace Teleport {
        constexpr uintptr_t Field_SafeZoneCenter    = 0x38;
        constexpr uintptr_t Field_SafeZoneRadius    = 0x40;
    }

    // ════════════════════════════════════════════════
    //  Collider / Hit System
    // ════════════════════════════════════════════════
    namespace Collider {
        constexpr uintptr_t Field_m_collider        = 0x10;
        constexpr uintptr_t Field_m_hitBoxType      = 0x18;
        constexpr uintptr_t Field_m_colliderInfoList = 0x20;
        constexpr uintptr_t GetPartByCollider       = 0x5067AE0;
        constexpr uintptr_t FindColliders           = 0x5067A00;
        constexpr uintptr_t ActiveColliders         = 0x5067720;
    }

    // ════════════════════════════════════════════════
    //  UMA / Avatar
    // ════════════════════════════════════════════════
    namespace UMA {
        constexpr uintptr_t Field_isLocalPlayer     = 0x80;
        constexpr uintptr_t Field_m_IsLocalPlayerUma = 0xE0;
        constexpr uintptr_t Field_umaData           = 0x28;     // UMAAvatarBase.umaData
        constexpr uintptr_t Field_skeleton          = 0x138;    // UMAData.skeleton
        constexpr uintptr_t Field_m_umaData_renderer = 0x38;   // Renderer.m_umaData
        constexpr uintptr_t Field_boneInfo          = 0x18;     // UMASkeleton.boneInfo
    }

    // ════════════════════════════════════════════════
    //  Network RUDP Opcodes
    // ════════════════════════════════════════════════
    namespace Network {
        constexpr int RUDP_TAKE_DAMAGE              = 106;
        constexpr int RUDP_TELEPORT_PLAYER          = 145;
        constexpr int RUDP_SAFEZONE_KILL_PENALTY    = 446;
    }

    // ════════════════════════════════════════════════
    //  Gizmo Drawing
    // ════════════════════════════════════════════════
    namespace Gizmo {
        constexpr uintptr_t DrawBox_OnDrawGizmos    = 0x336FCDC;
        constexpr uintptr_t DrawSphere_OnDrawGizmos = 0x336FDE0;
        constexpr uintptr_t Field_LineColor         = 0x20;
    }

    // ════════════════════════════════════════════════
    //  HP System
    // ════════════════════════════════════════════════
    namespace HP {
        constexpr uintptr_t Field_m_HP              = 0xA4;     // From dump line 7762
    }

    // ════════════════════════════════════════════════
    //  Anti-Ban Patching
    // ════════════════════════════════════════════════
    namespace AntiBan {
        constexpr uintptr_t InitBase                = 0xA986E9C;
        // Patch strategies:
        // 1. NOP the anti-cheat init call at InitBase
        // 2. Hook il2cpp_init to skip TEA/ACE Shield
        // 3. Patch ptrace to prevent debugger detection
        // 4. Cloak /proc/self/maps from scanning
    }
}

#endif // OFFSETS_H
