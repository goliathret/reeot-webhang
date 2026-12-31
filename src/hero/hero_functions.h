#pragma once

#include <reeot/reeot.hpp>

namespace hero::call {

using reeot::BigF32;
using reeot::BigVector;
using reeot::Function;

constexpr Function<void(uint32_t hero, uint32_t state)> kSetNextState{
    reeot::function::eot_BaseHeroSM_SetNextState};
constexpr Function<bool(uint32_t ability)> kIsAbilityUnlocked{
    reeot::function::eot_IsAbilityUnlocked};

constexpr Function<void(double gravity)> kSetOwnGravity{reeot::function::eot_SetOwnGravity};
constexpr Function<void(uint32_t hero)> kUpdateHeight{reeot::function::eot_BaseHeroSM_UpdateHeight};
constexpr Function<void(BigVector* way, uint32_t hero, const BigVector* plane, BigF32* amount)>
    kGetStickDirection{reeot::function::eot_BaseHeroSM_GetStickDirection};
constexpr Function<void(uint32_t turn, const BigVector* front, const BigVector* up)> kSetTurn{
    reeot::function::eot_OrientationHelper_SetTarget};
constexpr Function<void(uint32_t turn, double seconds, uint32_t object)> kUpdateTurn{
    reeot::function::eot_OrientationHelper_Update};

constexpr Function<uint32_t(uint32_t surface, const BigVector* normal)> kGetCrawlType{
    reeot::function::eot_BaseHeroSM_GetCrawlType};
constexpr Function<void(uint32_t hero, const BigVector* place, const BigVector* normal,
                        uint32_t type, uint32_t)>
    kStartCrawl{reeot::function::eot_BaseHeroSM_StartTransitToCrawl};
constexpr Function<void(uint32_t hero)> kStartCrawlToJump{
    reeot::function::eot_BaseHeroSM_StartCrawlToJump};
constexpr Function<void(uint32_t hero)> kInitSwingPhysics{
    reeot::function::eot_BaseHeroSM_InitSwingPhysics};

constexpr Function<void(uint32_t animations, uint32_t set, uint32_t animation, uint32_t flags,
                        uint32_t, double blend_time, double, double, double, uint32_t)>
    kPlayAnimation{reeot::function::eot_AnimTreeHelper_Play};
constexpr Function<void(uint32_t shooter)> kStartShot{reeot::function::eot_HeroWebShot_Start};
constexpr Function<void(uint32_t shooter, uint32_t)> kStopShot{
    reeot::function::eot_HeroWebShot_Stop};
constexpr Function<void(uint32_t camera, reeot::Array<BigVector, 3>* directions, uint32_t)>
    kGetCameraDirections{reeot::function::eot_Camera_GetDirections};

struct CameraEntry {
  reeot::BigU32 priority;  // The highest one shows him
  reeot::BigU32 layer;
  reeot::BigU32 camera;
  reeot::BigU32 in_type;
  BigF32 in_time;
  reeot::BigU32 out_type;
  BigF32 out_time;
  reeot::BigU32 in_blend;
  reeot::BigU32 out_blend;
};
static_assert(sizeof(CameraEntry) == 36);

constexpr Function<void(uint32_t manager, const CameraEntry* entry)> kAddCamera{0x880BDFF0};
constexpr Function<void(uint32_t manager, const CameraEntry* entry)> kRemoveCamera{0x880BE150};

}  // namespace hero::call
