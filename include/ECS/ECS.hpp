#pragma once

#include "Core/Types.hpp"
#include <array>
#include <bitset>
#include <vector>
#include <queue>
#include <type_traits>
#include <functional>
#include <memory>

namespace MetaForge {

// Forward declarations
class Entity;
class Component;
class System;
class World;

// Component type registry for compile-time type to ID mapping
class ComponentRegistry {
public:
    template<typename T>
    [[nodiscard]] static ComponentTypeID getComponentTypeID() {
        static ComponentTypeID id = s_nextID++;
        return id;
    }

    [[nodiscard]] static ComponentTypeID getNextID() { return s_nextID; }

private:
    inline static ComponentTypeID s_nextID = 0;
};

// Base component class
class Component {
public:
    virtual ~Component() = default;
    Entity* getEntity() const { return m_entity; }
    void setEntity(Entity* entity) { m_entity = entity; }

protected:
    Entity* m_entity = nullptr;
};

// Entity class - lightweight handle to an entity in the world
class Entity {
public:
    Entity() = default;
    explicit Entity(EntityID id, World* world) : m_id(id), m_world(world) {}

    [[nodiscard]] EntityID getID() const { return m_id; }
    [[nodiscard]] bool isValid() const { return m_id != INVALID_ENTITY_ID; }
    [[nodiscard]] bool isAlive() const;

    // Component management
    template<typename T, typename... Args>
    T& addComponent(Args&&... args);

    template<typename T>
    [[nodiscard]] T& getComponent();

    template<typename T>
    [[nodiscard]] const T& getComponent() const;

    template<typename T>
    [[nodiscard]] bool hasComponent() const;

    template<typename T>
    void removeComponent();

    template<typename T>
    [[nodiscard]] T* tryGetComponent();

    template<typename T>
    [[nodiscard]] const T* tryGetComponent() const;

    // Entity operations
    void destroy();
    [[nodiscard]] std::string getName() const { return m_name; }
    void setName(const std::string& name) { m_name = name; }

private:
    EntityID m_id = INVALID_ENTITY_ID;
    World* m_world = nullptr;
    std::string m_name;

    friend class World;
};

// Archetype bitmask for entity filtering (supports up to 256 component types)
using ArchetypeMask = std::bitset<256>;

// Archetype definition
struct Archetype {
    ArchetypeMask mask;
    std::vector<EntityID> entities;
};

// World class - manages all entities and components
class World {
public:
    World();
    ~World();

    // Entity management
    Entity createEntity();
    Entity createEntity(const std::string& name);
    void destroyEntity(EntityID entity);
    void destroyEntity(Entity& entity);

    [[nodiscard]] Entity getEntity(EntityID id) const;
    [[nodiscard]] bool isEntityAlive(EntityID id) const;
    [[nodiscard]] size_t getEntityCount() const { return m_aliveEntities.count(); }
    [[nodiscard]] size_t getMaxEntityID() const { return m_maxEntityID; }

    // Component management
    template<typename T, typename... Args>
    T& addComponent(Entity entity, Args&&... args);

    template<typename T>
    [[nodiscard]] T& getComponent(Entity entity);

    template<typename T>
    [[nodiscard]] const T& getComponent(Entity entity) const;

    template<typename T>
    [[nodiscard]] bool hasComponent(Entity entity) const;

    template<typename T>
    void removeComponent(Entity entity);

    // System registration
    template<typename T, typename... Args>
    T& addSystem(Args&&... args);

    template<typename T>
    [[nodiscard]] T& getSystem();

    template<typename T>
    void removeSystem();

    // Update all systems
    void update(f32 deltaTime);

    // Cleanup
    void cleanup();

private:
    static constexpr size_t MAX_ENTITIES = 100000;

    std::bitset<MAX_ENTITIES> m_aliveEntities;
    std::queue<EntityID> m_availableEntityIDs;
    EntityID m_maxEntityID = 0;

    std::unordered_map<EntityID, ArchetypeMask> m_entityArchetypes;
    std::unordered_map<ComponentTypeID, std::unordered_map<EntityID, Unique<Component>>> m_components;
    std::unordered_map<std::size_t, Unique<System>> m_systems;

    friend class Entity;
};

// CRTP helper for systems
class System {
public:
    virtual ~System() = default;
    virtual void init(World& world) {}
    virtual void update(f32 deltaTime) = 0;
    virtual void shutdown() {}

    void setWorld(World* world) { m_world = world; }
    [[nodiscard]] World* getWorld() const { return m_world; }

protected:
    World* m_world = nullptr;
};

// Template implementations must be in header
template<typename T, typename... Args>
T& Entity::addComponent(Args&&... args) {
    if (!m_world) throw std::runtime_error("Entity has no world");
    return m_world->addComponent<T>(*this, std::forward<Args>(args)...);
}

template<typename T>
T& Entity::getComponent() {
    if (!m_world) throw std::runtime_error("Entity has no world");
    return m_world->getComponent<T>(*this);
}

template<typename T>
const T& Entity::getComponent() const {
    if (!m_world) throw std::runtime_error("Entity has no world");
    return m_world->getComponent<T>(*this);
}

template<typename T>
bool Entity::hasComponent() const {
    if (!m_world) return false;
    return m_world->hasComponent<T>(*this);
}

template<typename T>
void Entity::removeComponent() {
    if (!m_world) return;
    m_world->removeComponent<T>(*this);
}

template<typename T>
T* Entity::tryGetComponent() {
    if (!m_world) return nullptr;
    return m_world->hasComponent<T>(*this) ? &m_world->getComponent<T>(*this) : nullptr;
}

template<typename T>
const T* Entity::tryGetComponent() const {
    if (!m_world) return nullptr;
    return m_world->hasComponent<T>(*this) ? &m_world->getComponent<T>(*this) : nullptr;
}

template<typename T, typename... Args>
T& World::addComponent(Entity entity, Args&&... args) {
    auto component = std::make_unique<T>(std::forward<Args>(args)...);
    component->setEntity(&entity);
    
    ComponentTypeID typeID = ComponentRegistry::getComponentTypeID<T>();
    m_entityArchetypes[entity.getID()].set(typeID);
    
    auto& componentRef = *component;
    m_components[typeID][entity.getID()] = std::move(component);
    return componentRef;
}

template<typename T>
T& World::getComponent(Entity entity) {
    ComponentTypeID typeID = ComponentRegistry::getComponentTypeID<T>();
    auto it = m_components.find(typeID);
    if (it == m_components.end()) {
        throw std::runtime_error("Component type not found");
    }
    
    auto compIt = it->second.find(entity.getID());
    if (compIt == it->second.end()) {
        throw std::runtime_error("Component not found on entity");
    }
    
    return static_cast<T&>(*compIt->second);
}

template<typename T>
const T& World::getComponent(Entity entity) const {
    ComponentTypeID typeID = ComponentRegistry::getComponentTypeID<T>();
    auto it = m_components.find(typeID);
    if (it == m_components.end()) {
        throw std::runtime_error("Component type not found");
    }
    
    auto compIt = it->second.find(entity.getID());
    if (compIt == it->second.end()) {
        throw std::runtime_error("Component not found on entity");
    }
    
    return static_cast<const T&>(*compIt->second);
}

template<typename T>
bool World::hasComponent(Entity entity) const {
    ComponentTypeID typeID = ComponentRegistry::getComponentTypeID<T>();
    auto it = m_components.find(typeID);
    if (it == m_components.end()) return false;
    return it->second.find(entity.getID()) != it->second.end();
}

template<typename T>
void World::removeComponent(Entity entity) {
    ComponentTypeID typeID = ComponentRegistry::getComponentTypeID<T>();
    auto it = m_components.find(typeID);
    if (it != m_components.end()) {
        it->second.erase(entity.getID());
        m_entityArchetypes[entity.getID()].reset(typeID);
    }
}

template<typename T, typename... Args>
T& World::addSystem(Args&&... args) {
    auto system = std::make_unique<T>(std::forward<Args>(args)...);
    system->setWorld(this);
    system->init(*this);
    
    T& systemRef = *system;
    m_systems[typeid(T).hash_code()] = std::move(system);
    return systemRef;
}

template<typename T>
T& World::getSystem() {
    auto it = m_systems.find(typeid(T).hash_code());
    if (it == m_systems.end()) {
        throw std::runtime_error("System not found");
    }
    return static_cast<T&>(*it->second);
}

template<typename T>
void World::removeSystem() {
    m_systems.erase(typeid(T).hash_code());
}

} // namespace MetaForge
