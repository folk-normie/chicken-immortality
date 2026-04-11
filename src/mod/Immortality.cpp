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
#include "mc/scripting/ServerScriptManager.h"
#include "mc/scripting/PluginExecutionGroup.h"
#include "mc/world/events/EventResult.h"
#include "mc/world/level/Level.h"
#include "mc/server/ServerInstance.h"

#define TARGET "minecraft:chicken"
#define PLAYER "minecraft:player"

LL_TYPE_INSTANCE_HOOK(
    ActorTeleportHook,
    HookPriority::Highest,
    Actor,
    &Actor::teleport,
    void,
    Vec3 const& pos,
    DimensionType dimId
) {
    if (getTypeName() == TARGET) return;
    origin(pos, dimId);
}

LL_TYPE_INSTANCE_HOOK(
    ActorTeleportRotationHook,
    HookPriority::Highest,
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

LL_TYPE_INSTANCE_HOOK(
    ActorDespawnHook,
    HookPriority::Highest,
    Actor,
    &Actor::$despawn,
    void
) {
    if (getTypeName() == TARGET) return;
    origin();
}

LL_TYPE_INSTANCE_HOOK(
    ActorKillHook,
    HookPriority::Highest,
    Actor,
    &Actor::$kill,
    void
) {
    if (getTypeName() == TARGET) return;
    origin();
}

LL_TYPE_INSTANCE_HOOK(
    ActorDieHook,
    HookPriority::Highest,
    Actor,
    &Actor::$die,
    void,
    ActorDamageSource const& source
) {
    if (getTypeName() == TARGET) return;
    origin(source);
}

LL_TYPE_INSTANCE_HOOK(
    ActorChangeDimHook,
    HookPriority::Highest,
    Actor,
    &Actor::$changeDimension,
    void,
    DimensionType toId
) {
    if (getTypeName() == TARGET) return;
    origin(toId);
}

LL_TYPE_INSTANCE_HOOK(
    ChickenSpawnProtectHook,
    HookPriority::Highest,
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
    if (id.getCanonicalName().getString() != TARGET && id.getCanonicalName().getString() != PLAYER) return nullptr;
    return origin(region, id, spawner, pos, naturalSpawn, surface, fromSpawner);
}

LL_TYPE_INSTANCE_HOOK(
    RemoveEntityFromChunkHook,
    HookPriority::Highest,
    LevelChunk,
    &LevelChunk::removeEntityFromChunk,
    bool,
    WeakEntityRef entityRef
) {
    auto actor = Actor::tryGetFromEntity(entityRef, true);
    if (actor && actor->getTypeName() == TARGET) return false;
    return origin(entityRef);
}

LL_TYPE_INSTANCE_HOOK(
    RemoveEntityFromWorldHook,
    HookPriority::Highest,
    LevelChunk,
    &LevelChunk::removeEntityFromWorld,
    bool,
    WeakEntityRef entityRef
) {
    auto actor = Actor::tryGetFromEntity(entityRef, true);
    if (actor && actor->getTypeName() == TARGET) return false;
    return origin(entityRef);
}

LL_TYPE_INSTANCE_HOOK(
    ScriptTickHook,
    HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::$onServerUpdateEnd,
    EventResult,
    ServerInstance& instance
) {
    return EventResult::StopProcessing;
}

LL_TYPE_INSTANCE_HOOK(
    ScriptInitHook,
    HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::$onServerThreadStarted,
    EventResult,
    ServerInstance& instance
) {
    return EventResult::StopProcessing;
}

LL_TYPE_INSTANCE_HOOK(
    ScriptLoadPluginsHook,
    HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::_loadPlugins,
    void,
    Level& serverLevel,
    bool fromReload
) {}

LL_TYPE_INSTANCE_HOOK(
    ScriptRunPluginsHook,
    HookPriority::Highest,
    ServerScriptManager,
    &ServerScriptManager::_runPlugins,
    void,
    PluginExecutionGroup exeGroup,
    ServerInstance& serverInstance
) {}

LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorTeleportHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorTeleportRotationHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorDespawnHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorKillHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorDieHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ActorChangeDimHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ChickenSpawnProtectHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(RemoveEntityFromChunkHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(RemoveEntityFromWorldHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ScriptTickHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ScriptInitHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ScriptLoadPluginsHook)
LL_AUTO_TYPE_INSTANCE_HOOK_REGISTER(ScriptRunPluginsHook)

void registerEvents() {
    EventBus::getInstance().emplaceListener<ActorHurtEvent>(
        [](ActorHurtEvent& ev) {
            if (ev.self().getTypeName() == TARGET) {
                ev.cancel();
            }
        }
    );
}