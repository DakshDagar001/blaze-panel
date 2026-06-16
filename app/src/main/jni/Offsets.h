#ifndef OFFSETS_H
#define OFFSETS_H

#include <cstdint>

// ═══════════════════════════════════════════════════════════
//  BlazeXiters — OB53 64-Bit ARM64 Offsets
//  Source: Max 64Bit OB53 Dump.cs | Image: Assembly-CSharp.dll
//  Architecture: ARM64
// ═══════════════════════════════════════════════════════════

namespace Offsets {

    // ════════════════════════════════════════════════
    //  AttackableEntity — COW.GamePlay.AttackableEntity
    // ════════════════════════════════════════════════
    namespace AttackableEntity {
        // Methods
        constexpr uintptr_t get_IsDead              = 0x680E724;
        constexpr uintptr_t set_IsDead              = 0x680E76C;
        constexpr uintptr_t GetAttackableCenterWS   = 0x680E7F4;
        constexpr uintptr_t GetAttackableRadius     = 0x680E858;
        constexpr uintptr_t GetHitDamagePos         = 0x680E8AC;
        constexpr uintptr_t IsVisible               = 0x680EB54;
        constexpr uintptr_t NeedAssist              = 0x680E918;
        constexpr uintptr_t CanAssistByWeapon       = 0x680E968;
        constexpr uintptr_t IsSameTeamWithPlayerID  = 0x680E9CC;
        constexpr uintptr_t get_CanBeLockedByAimAssist = 0x680F11C;
        constexpr uintptr_t TakeDamage              = 0x680EAEC;
        constexpr uintptr_t TakeHealing             = 0x680EB54;
        constexpr uintptr_t get_LockedAimingCollider = 0x680EA60;
        constexpr uintptr_t set_LockedAimingCollider = 0x680EA68;

        // Field offsets
        constexpr uintptr_t Field_IsDead            = 0x7C;
        constexpr uintptr_t Field_LockedAimingCollider = 0x80;
    }

    // ════════════════════════════════════════════════
    //  Player — COW.GamePlay.Player
    // ════════════════════════════════════════════════
    namespace Player {
        // Methods
        constexpr uintptr_t get_UserID              = 0x684BF1C;
        constexpr uintptr_t GetShowUserID           = 0x684BFC8;
        constexpr uintptr_t get_PlayerID            = 0x68246B8;
        constexpr uintptr_t get_ServiceGroupID      = 0x684C150;
        constexpr uintptr_t get_TeamIndex           = 0x684C254;
        constexpr uintptr_t set_TeamIndex           = 0x684C25C;
        constexpr uintptr_t get_KillerPlayerID      = 0x684C270;
        constexpr uintptr_t get_NickName            = 0x684C3A0;
        constexpr uintptr_t get_FixedNickNameWithAlias = 0x684C454;
        constexpr uintptr_t get_GroupName            = 0x684C29C;
        constexpr uintptr_t get_IsDoingAction       = 0x684CA94;
        constexpr uintptr_t get_HasVest             = 0x684CC28;
        constexpr uintptr_t get_HasHelmet           = 0x684CCF8;
        constexpr uintptr_t get_IsReady             = 0x684CF70;
        constexpr uintptr_t get_CharacterController = 0x684CEC8;
        constexpr uintptr_t GetAttackableCenterWS   = 0x684BDE8;
        constexpr uintptr_t GetAttackableRadius     = 0x684BE40;
        constexpr uintptr_t GetRuntimeMainCameraTransform = 0x684B5D4;
        constexpr uintptr_t get_IsSamoAI            = 0x684C028;

        // Field offsets
        constexpr uintptr_t Field_IsFrozenKnockDown = 0xA8;
        constexpr uintptr_t Field_isInZeppelin      = 0x294;
        constexpr uintptr_t Field_UseAimForwardAsForward = 0x2D4;
        constexpr uintptr_t Field_MainCameraTransform = 0x398;
        constexpr uintptr_t Field_IsCadet           = 0x3B0;
        constexpr uintptr_t Field_PlayerID          = 0x3B8;
        constexpr uintptr_t Field_TeamModeID        = 0x3E4;
        constexpr uintptr_t Field_OriginalNickName  = 0x448;
        constexpr uintptr_t Field_IsClientBot       = 0x450;
        constexpr uintptr_t Field_JumpCount         = 0x204;
        constexpr uintptr_t Field_InventoryMap3P    = 0x230;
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
        constexpr uintptr_t get_AimAssistDistance    = 0x7E43F74;
        constexpr uintptr_t set_AimAssistDistance    = 0x7E43F7C;
    }

    // ════════════════════════════════════════════════
    //  Crosshair / Drag Headshot
    // ════════════════════════════════════════════════
    namespace Crosshair {
        // Methods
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
    }

    // ════════════════════════════════════════════════
    //  DamageInfo — ELMGJKHIIAA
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

        // Static methods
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
    }

    // ════════════════════════════════════════════════
    //  Guest / Account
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
    //  Collider / Bone System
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
    //  Bone System
    // ════════════════════════════════════════════════
    namespace Bones {
        constexpr uintptr_t Field_m_Bones           = 0x50;
        constexpr uintptr_t Field_AnimationBaseSpeed = 0x4C;
    }

    // ════════════════════════════════════════════════
    //  UMA / Avatar
    // ════════════════════════════════════════════════
    namespace UMA {
        constexpr uintptr_t Field_isLocalPlayer     = 0x80;
        constexpr uintptr_t Field_m_IsLocalPlayerUma = 0xE0;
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
}

#endif // OFFSETS_H
