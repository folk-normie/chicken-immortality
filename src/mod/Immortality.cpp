#include "mod/MyMod.h"
#include "ll/api/memory/Hook.h"
#include "ll/api/event/EventBus.h"
#include "ll/api/event/entity/ActorHurtEvent.h"
#include "mc/world/actor/Actor.h"
#include "mc/world/actor/ActorDamageSource.h"
#include "mc/world/actor/ActorDefinitionIdentifier.h"
#include "mc/world/level/BlockSource.h"
#include "mc/world/level/Spawner.h"
#include "mc/world/level/chunk/LevelChunk.h"
#include "mc/deps/core/utility/AutomaticID.h"
#include "mc/deps/core/math/Vec2.h"
#include "mc/deps/core/math/Vec3.h"
#include "mc/world/actor/Mob.h"
#include "mc/deps/game_refs/WeakRef.h"
#include "mc/deps/ecs/WeakEntityRef.h"
#include "mc/deps/ecs/gamerefs_entity/EntityContext.h"
#include "mc/scripting/ServerScriptManager.h"
#include "mc/scripting/PluginExecutionGroup.h"
#include "mc/world/events/EventResult.h"
#include "mc/world/level/Level.h"
#include "mc/server/ServerInstance.h"

#define TARGET "minecraft:chicken"
#define PLAYER "minecraft:player"

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorTeleportHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::teleport,
    void,
    Vec3 const& pos,
    DimensionType dimId
) {
    if (getTypeName() == TARGET) return;
    origin(pos, dimId);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorTeleportRotationHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::teleport,
    void,
    Vec3 const& pos,
    DimensionType dimId,
    Vec2 const& rotation
) {
    if (getTypeName() == TARGET) return;
    origin(pos, dimId, rotation);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorDespawnHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::$despawn,
    void
) {
    if (getTypeName() == TARGET) return;
    origin();
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorKillHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::$kill,
    void
) {
    if (getTypeName() == TARGET) return;
    origin();
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorDieHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::$die,
    void,
    ActorDamageSource const& source
) {
    if (getTypeName() == TARGET) return;
    origin(source);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ActorChangeDimHook,
    ll::memory::HookPriority::Highest,
    Actor,
    &Actor::$changeDimension,
    void,
    DimensionType toId
) {
    if (getTypeName() == TARGET) return;
    origin(toId);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ChickenSpawnProtectHook,
    ll::memory::HookPriority::Highest,
    Spawner,
    &Spawner::$spawnMob,
    Mob*,
    BlockSource&                     region,
    ActorDefinitionIdentifier const& id,
    Actor*                           spawner,
    Vec3 const&                      pos,
    bool                             naturalSpawn,
    bool                             surface,
    bool                             fromSpawner
) {
    std::string name = id.mFullName;
    if (name != TARGET && name != PLAYER) return nullptr;
    return origin(region, id, spawner, pos, naturalSpawn, surface, fromSpawner);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    RemoveEntityFromChunkHook,
    ll::memory::HookPriority::Highest,
    LevelChunk,
    &LevelChunk::removeEntityFromChunk,
    bool,
    WeakEntityRef entityRef
) {
    if (entityRef) {
        auto& ctx = entityRef.get();
        auto actor = Actor::tryGetFromEntity(ctx, true);
        if (actor && actor->getTypeName() == TARGET) return false;
    }
    return origin(entityRef);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    RemoveEntityFromWorldHook,
    ll::memory::HookPriority::Highest,
    LevelChunk,
    &LevelChunk::removeEntityFromWorld,
    bool,
    WeakEntityRef entityRef
) {
    if (entityRef) {
        auto& ctx = entityRef.get();
        auto actor = Actor::tryGetFromEntity(ctx, true);
        if (actor && actor->getTypeName() == TARGET) return false;
    }
    return origin(entityRef);
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ScriptTickHook,
    ll::memory::HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::$onServerUpdateEnd,
    EventResult,
    ServerInstance& instance
) {
    return EventResult::StopProcessing;
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ScriptInitHook,
    ll::memory::HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::$onServerThreadStarted,
    EventResult,
    ServerInstance& instance
) {
    return EventResult::StopProcessing;
}

LL_AUTO_TYPE_INSTANCE_HOOK(
    ScriptRunPluginsHook,
    ll::memory::HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::_runPlugins,
    void,
    PluginExecutionGroup exeGroup,
    ServerInstance& serverInstance
) {}

void registerEvents() {
    ll::event::EventBus::getInstance().emplaceListener<ll::event::ActorHurtEvent>(
        [](ll::event::ActorHurtEvent& ev) {
            if (ev.self().getTypeName() == TARGET) {
                ev.cancel();
            }
        }
    );
}