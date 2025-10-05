#pragma once

#include "Gyros/common.h"
#include "Gyros/UUID.h"
#include <typeindex>
#include <unordered_map>
#include <optional>

namespace Gyros {

	using AssetHandle = UUID;
	using AssetType = std::type_index;

	inline const AssetHandle INVALID_ASSET = INVALID_UUID;

	class Asset {
	protected:
		AssetType m_type;
		AssetHandle m_handle;
	public:
		std::optional<std::string> assetName;

		Asset(AssetType type, AssetHandle handle) : m_type(type), m_handle(handle) {}
		Asset(AssetType type, AssetHandle handle, const std::string& assetName) : m_type(type), m_handle(handle), assetName(assetName) {}

		AssetType GetAssetType() const {
			return m_type;
		}

		AssetHandle GetAssetHandle() const {
			return m_handle;
		}
	};

	class AssetManager;

	class IAssetLoader {
	public:
		virtual Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> previous = nullptr) = 0;
	};

	template <typename T>
	class AssetLoader : public IAssetLoader {
	public:
		Ref<Asset> asset;
		AssetLoader(Ref<Asset> asset) : asset(asset) {}

		Ref<Asset> Load(AssetHandle, AssetManager&, Ref<Asset>) override {
			return asset;
		}
	};
	
	class AssetManager {
	private:
		std::unordered_map<AssetHandle, Ref<Asset>> m_assets;
		std::unordered_map<AssetHandle, UniqueRef<IAssetLoader>> m_assetLoaders;
	public:
		bool IsValidAsset(AssetHandle handle) const {
			return m_assets.contains(handle);
		}

		const Ref<Asset>& GetAsset(AssetHandle handle) const {
			THROW_IFN(IsValidAsset(handle));
			return m_assets.at(handle);
		}

		template <typename T>
		Ref<T> Get(AssetHandle handle) const {
			Ref<Asset> asset = GetAsset(handle);
			GS_ASSERT(asset->GetAssetType() == typeid(T));

			return CastRef<T>(asset);
		}

		IAssetLoader& GetAssetLoader(AssetHandle handle) const {
			THROW_IFN(IsValidAsset(handle));
			return *m_assetLoaders.at(handle);
		}

		template <typename T>
		AssetLoader<T>& GetLoader(AssetHandle handle) const {
			IAssetLoader& loader = GetAssetLoader(handle);
			GS_ASSERT(GetAsset(handle)->GetAssetType() == typeid(T));

			return static_cast<AssetLoader<T>&>(loader);
		}

		Ref<Asset> LoadAsset(AssetType type, AssetHandle handle, UniqueRef<IAssetLoader> loader, const std::string& assetName = "") {
			try {
				Ref<Asset> asset = loader->Load(handle, *this);
				asset->assetName = assetName;

				m_assets.insert(std::make_pair(asset->GetAssetHandle(), asset));
				m_assetLoaders.insert(std::make_pair(asset->GetAssetHandle(), std::move(loader)));
				return asset;
			} catch (const std::exception& error) {
				THROW("Error encountered while loading asset \"{}\":{}", assetName, error.what());
			}
		}

		Ref<Asset> LoadAsset(AssetType type, UniqueRef<IAssetLoader> loader, const std::string& assetName = "") { 
			return LoadAsset(type, AssetHandle(), std::move(loader), assetName);
		}

		template <typename T, typename LOADER = AssetLoader<T>, typename... LOADER_ARGUMENTS>
		Ref<T> Load(LOADER_ARGUMENTS&&... args) {
			return CastRef<T>(LoadAsset(AssetType(typeid(T)), MakeUniqueRef<LOADER>(std::forward<LOADER_ARGUMENTS>(args)...)));
		}

		template <typename T, typename LOADER = AssetLoader<T>, typename... LOADER_ARGUMENTS>
		Ref<T> LoadNamed(const std::string& name, LOADER_ARGUMENTS&&... args) {
			return CastRef<T>(LoadAsset(AssetType(typeid(T)), MakeUniqueRef<LOADER>(std::forward<LOADER_ARGUMENTS>(args)...), name));
		}

		void ReloadAsset(AssetHandle handle) {
			GetAssetLoader(handle).Load(handle, *this, GetAsset(handle));
		}

		void RemoveAsset(AssetHandle handle) {
			m_assets.erase(handle);
			m_assetLoaders.erase(handle);
		}

		std::unordered_map<AssetHandle, Ref<Asset>>::iterator begin() { return m_assets.begin(); }
		std::unordered_map<AssetHandle, Ref<Asset>>::iterator end() { return m_assets.end(); }
		std::unordered_map<AssetHandle, Ref<Asset>>::const_iterator begin() const { return m_assets.begin(); }
		std::unordered_map<AssetHandle, Ref<Asset>>::const_iterator end() const { return m_assets.end(); }
	};
}