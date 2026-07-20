#include "ECS/ECS.hpp"

namespace MetaForge {

bool Entity::isAlive() const {
    return m_world && m_world->isEntityAlive(m_id);
}

void Entity::destroy() {
    if (m_world) {
        m_world->destroyEntity(*this);
    }
}

World::World() {
    // Initialize entity ID pool
    for (EntityID i = 0; i < MAX_ENTITIES; ++i) {
        m_availableEntityIDs.push(i);
    }
}

World::~World() {
    cleanup();
}

Entity World::createEntity() {
    if (m_availableEntityIDs.empty()) {
        throw std::runtime_error("Maximum entity count reached");
    }

    EntityID id = m_availableEntityIDs.front();
    m_availableEntityIDs.pop();
    
    m_aliveEntities.set(id);
    if (id >= m_maxEntityID) {
        m_maxEntityID = id + 1;
    }

    return Entity(id, this);
}

Entity World::createEntity(const std::string& name) {
    Entity entity = createEntity();
    entity.setName(name);
    return entity;
}

void World::destroyEntity(EntityID id) {
    if (!isEntityAlive(id)) return;

    m_aliveEntities.reset(id);
    m_availableEntityIDs.push(id);
    m_entityArchetypes.erase(id);

    // Remove all components from this entity
    for (auto& [typeID, componentMap] : m_components) {
        componentMap.erase(id);
    }
}

void World::destroyEntity(Entity& entity) {
    destroyEntity(entity.getID());
}

Entity World::getEntity(EntityID id) const {
    if (isEntityAlive(id)) {
        return Entity(id, const_cast<World*>(this));
    }
    return Entity();
}

bool World::isEntityAlive(EntityID id) const {
    return id < MAX_ENTITIES && m_aliveEntities.test(id);
}

void World::update(f32 deltaTime) {
    for (auto& [hash, system] : m_systems) {
        system->update(deltaTime);
    }
}

void World::cleanup() {
    for (auto& [hash, system] : m_systems) {
        system->shutdown();
    }
    m_systems.clear();
    m_components.clear();
    m_entityArchetypes.clear();
    m_aliveEntities.reset();
    m_maxEntityID = 0;

    // Reset available IDs
    while (!m_availableEntityIDs.empty()) {
        m_availableEntityIDs.pop();
    }
    for (EntityID i = 0; i < MAX_ENTITIES; ++i) {
        m_availableEntityIDs.push(i);
    }
}

} // namespace MetaForge
