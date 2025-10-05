#pragma once

#include "Gyros/common.h"
#include "Gyros/UUID.h"
#include <typeindex>
#include <unordered_map>
#include <unordered_set>

namespace Gyros {

	using EntityID = UUID;
	using ComponentType = std::type_index;

	inline const EntityID INVALID_ENTITY = INVALID_UUID;

	class EntityReferenceCounter {
	private:
		std::unordered_map<EntityID, unsigned int> m_referenceCounter;
	
	public:
		bool IsValidEntity(EntityID entity) const {
			return m_referenceCounter.contains(entity);
		}

		void Increase(EntityID entity) {
			m_referenceCounter[entity]++;
		}

		bool Decrease(EntityID entity) {
			if (!m_referenceCounter.contains(entity)) {
				GS_WARN("Decrease on invalid entity");
				return false;
			}

			m_referenceCounter.at(entity)--;
			if (m_referenceCounter.at(entity) == 0) {
				m_referenceCounter.erase(entity);
				return true;
			}

			return false;
		}

		size_t size() const {
			return m_referenceCounter.size();
		}

		std::unordered_map<EntityID, unsigned int>::iterator begin() { return m_referenceCounter.begin(); }
		std::unordered_map<EntityID, unsigned int>::const_iterator begin() const { return m_referenceCounter.begin(); }
		std::unordered_map<EntityID, unsigned int>::iterator end() { return m_referenceCounter.end(); }
		std::unordered_map<EntityID, unsigned int>::const_iterator end() const { return  m_referenceCounter.end(); }
	};

	class EntityHierarchy {
	private:
		std::unordered_map<EntityID, EntityID> m_parentMap;
		std::unordered_map<EntityID, std::unordered_set<EntityID>> m_childrenMap;

	public:
		void Orphan(EntityID child) {
			if (!m_parentMap.contains(child))
				return;

			EntityID parent = m_parentMap.at(child);
			m_parentMap.erase(parent);
			m_childrenMap.at(parent).erase(child);

			if (m_childrenMap.at(parent).empty())
				m_childrenMap.erase(parent);
		}

		void OrphanChildren(EntityID parent) {
			if (!m_childrenMap.contains(parent))
				return;

			for (EntityID child : m_childrenMap.at(parent))
				m_parentMap.erase(child);

			m_childrenMap.erase(parent);
		}

		void SetParent(EntityID child, EntityID parent) {
			Orphan(child);
			if (parent == INVALID_ENTITY)
				return;

			m_parentMap[child] = parent;
			m_childrenMap[parent].insert(child);
		}

		EntityID GetParent(EntityID child) {
			return m_parentMap.contains(child) ? m_parentMap.at(child) : INVALID_ENTITY;
		}

		const std::unordered_set<EntityID>& GetChildren(EntityID parent) const {
			static std::unordered_set<EntityID> emptySet;
			return m_childrenMap.contains(parent) ? m_childrenMap.at(parent) : emptySet;
		}
	};

	class IComponentPool {
	protected:
		EntityReferenceCounter* m_referenceCounter;
		EntityHierarchy* m_hierarchy;

	public:
		IComponentPool(EntityReferenceCounter* referenceCounter, EntityHierarchy* hierarchy) 
			: m_referenceCounter(referenceCounter), m_hierarchy(hierarchy) {}

		virtual ~IComponentPool() = default;

		virtual UniqueRef<IComponentPool> MakeNewInstance(EntityReferenceCounter* referenceCounter, EntityHierarchy* hierarchy) const = 0;

		virtual bool Contains(EntityID entity) const = 0;

		virtual const void* GetGeneric(EntityID entity) const = 0;
		virtual void* GetGeneric(EntityID entity) = 0;
		virtual void* GetOrDefaultGeneric(EntityID entity) = 0;

		virtual void SetGeneric(EntityID entity, const void* component) = 0;
		virtual void SetDefault(EntityID entity) = 0;

		virtual void Remove(EntityID entity) = 0;
		
		void RemoveRecursively(EntityID entity) {
			for (EntityID child : m_hierarchy->GetChildren(entity))
				RemoveRecursively(child);
			Remove(entity);
		}

		virtual std::vector<EntityID> RetrieveEntities() const = 0;
	};

	template <typename T>
	class ComponentPool : public IComponentPool {
	private:
		std::unordered_map<EntityID, T> m_components;
	
	public:
		ComponentPool(EntityReferenceCounter* referenceCounter, EntityHierarchy* hierarchy) 
			: IComponentPool(referenceCounter, hierarchy) {}

		UniqueRef<IComponentPool> MakeNewInstance(EntityReferenceCounter* referenceCounter, EntityHierarchy* hierarchy) const override {
			return MakeUniqueRef<ComponentPool<T>>(referenceCounter, hierarchy);
		}

		bool Contains(EntityID entity) const override {
			return m_components.contains(entity);
		}

		const T& Get(EntityID entity) const {
			THROW_IFN(Contains(entity));
			return m_components.at(entity);
		}

		T& Get(EntityID entity) {
			THROW_IFN(Contains(entity));
			return m_components.at(entity);
		}

		const void* GetGeneric(EntityID entity) const override { return &Get(entity); }
		void* GetGeneric(EntityID entity) override { return &Get(entity); }

		T& GetOrDefault(EntityID entity) {
			if (!Contains(entity))
				SetDefault(entity);
			return Get(entity);
		}

		void* GetOrDefaultGeneric(EntityID entity) override { return &GetOrDefault(entity); }

		template <typename U>
		void Set(EntityID entity, U&& component) {
			THROW_IF(entity == INVALID_ENTITY);
			bool containsEntityBefore = m_components.contains(entity);
			m_components[entity] = std::forward<U>(component);

			if (!containsEntityBefore)
				m_referenceCounter->Increase(entity);
		}

		void SetGeneric(EntityID entity, const void* component) override { Set(entity, *static_cast<const T*>(component)); }
		void SetDefault(EntityID entity) override { Set(entity, T()); }

		void Remove(EntityID entity) override {
			m_components.erase(entity);
			if (m_referenceCounter->Decrease(entity)) {
				m_hierarchy->Orphan(entity);
				m_hierarchy->OrphanChildren(entity);
			}
		}

		std::vector<EntityID> RetrieveEntities() const override {
			std::vector<EntityID> result;
			for (const auto& [entity, component] : m_components)
				result.push_back(entity);

			return result;
		}

		std::unordered_map<EntityID, T>::iterator begin() { return m_components.begin(); }
		std::unordered_map<EntityID, T>::const_iterator begin() const { return m_components.begin(); }
		std::unordered_map<EntityID, T>::iterator end() { return m_components.end(); }
		std::unordered_map<EntityID, T>::const_iterator end() const { return m_components.end(); }
	};

	class EntityRegistry {
	private:
		std::unordered_map<ComponentType, UniqueRef<IComponentPool>> m_pools;
		EntityReferenceCounter m_referenceCounter;
		EntityHierarchy m_hierarchy;

	public:
		const EntityReferenceCounter& GetReferenceCounter() const { return m_referenceCounter; }
		const EntityHierarchy& GetHierarchy() const { return m_hierarchy; }
		EntityReferenceCounter& GetReferenceCounter() { return m_referenceCounter; }
		EntityHierarchy& GetHierarchy() { return m_hierarchy; }

		bool IsComponentRegistered(ComponentType type) const {
			return m_pools.contains(type); 
		}

		void RegisterComponent(ComponentType type, UniqueRef<IComponentPool> pool) {
			m_pools.insert(std::make_pair(type, std::move(pool)));
		}

		template <typename T>
		void RegisterComponent() { 
			RegisterComponent(typeid(T), MakeUniqueRef<ComponentPool<T>>(&m_referenceCounter, &m_hierarchy)); 
		}

		const IComponentPool& GetComponentPool(ComponentType type) const {
			THROW_IFN(IsComponentRegistered(type));
			return *m_pools.at(type);
		}

		IComponentPool& GetComponentPool(ComponentType type) {
			THROW_IFN(IsComponentRegistered(type));
			return *m_pools.at(type);
		}

		template <typename T>
		const ComponentPool<T>& GetComponentPool() const {
			return static_cast<const ComponentPool<T>&>(GetComponentPool(typeid(T)));
		}

		template <typename T>
		ComponentPool<T>& GetComponentPool() {
			if (!IsComponentRegistered(typeid(T)))
				RegisterComponent<T>();
			return static_cast<ComponentPool<T>&>(GetComponentPool(typeid(T)));
		}

		bool IsValidEntity(EntityID entity) const {
			return m_referenceCounter.IsValidEntity(entity);
		}

		template <typename FIRST_COMPONENT, typename... OTHER_COMPONENTS>
		std::enable_if_t<sizeof...(OTHER_COMPONENTS) == 0, bool> HasComponents(EntityID entity) {
			return GetComponentPool<FIRST_COMPONENT>().Contains(entity);
		}

		template <typename FIRST_COMPONENT, typename... OTHER_COMPONENTS>
		std::enable_if_t<sizeof...(OTHER_COMPONENTS) != 0, bool> HasComponents(EntityID entity) {
			return HasComponents<FIRST_COMPONENT>(entity) && HasComponents<OTHER_COMPONENTS...>(entity);
		}

		template <typename T, typename U>
		void AddComponent(EntityID entity, U&& component) {
			GetComponentPool<T>().Set(entity, std::forward<U>(component));
		}

		template <typename T>
		const T& GetComponent(EntityID entity) const {
			return GetComponentPool<T>().Get(entity);
		}

		template <typename T>
		T& GetComponent(EntityID entity) {
			return GetComponentPool<T>().Get(entity);
		}

		template <typename T>
		T& GetComponentOrDefault(EntityID entity) {
			return GetComponentPool<T>().GetOrDefault(entity);
		}

		template <typename T, typename U>
		T& GetComponentOrDefault(EntityID entity, U&& defaultComponent) {
			return GetComponentPool<T>().GetOrDefault(entity, std::forward<U>(defaultComponent));
		}

		template <typename T>
		void Remove(EntityID entity) {
			GetComponentPool<T>().Remove(entity);
		}

		template <typename T>
		void RemoveRecursively(EntityID entity) {
			GetComponentPool<T>().RemoveRecursively(entity);
		}

		void RemoveEntity(EntityID entity) {
			for (auto& entry : m_pools)
				entry.second->Remove(entity);
		}

		void RemoveEntityRecursively(EntityID entity) {
			for (auto& entry : m_pools)
				entry.second->RemoveRecursively(entity);
		}

		std::unordered_map<ComponentType, std::unique_ptr<IComponentPool>>::iterator begin() { return m_pools.begin(); }
		std::unordered_map<ComponentType, std::unique_ptr<IComponentPool>>::const_iterator begin() const { return m_pools.begin(); }
		std::unordered_map<ComponentType, std::unique_ptr<IComponentPool>>::iterator end() { return m_pools.end(); }
		std::unordered_map<ComponentType, std::unique_ptr<IComponentPool>>::const_iterator end() const { return m_pools.end(); }
	};
}