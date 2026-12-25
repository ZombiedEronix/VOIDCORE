#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "File.hpp"
#include "VPAKReading.hpp"
#include "GarbageCollector/Ref.hpp"
#include "Assets/AssetRegistry.hpp"
#include "Debug.h"
// #include "Font.hpp"

class ResourceManager
{
public:
	static bool MountPak(const std::string &pakPath);

	/// @brief Get's file from resources
	/// @param basePath path to file
	/// @return loaded file
	static const Ref<VoidCore::Assets::File> GetFile(const std::string &path, bool useCache = true);

	/// @brief Universal method for loading resources
	/// @param basePath path to asset
	/// @return loaded asset
	template <typename T>
	static Ref<T> Load(const std::string &path)
	{
		static_assert(std::is_base_of_v<Object, T>, "T must derive from Object");

		auto it = cache.find(path);
		if (it != cache.end())
		{
			return static_cast<T *>(it->second.Get());
		}

		auto fileAsset = GetFile(path, false);
		if (!fileAsset || fileAsset->IsEmpty())
		{
			Debug::LogError("ResourceManager: File not found -> " + path);
			return nullptr;
		}

		Ref<T> asset = AssetRegistry::Load<T>(*fileAsset);
		if (asset)
		{
			cache[path] = asset.Get();
		}
		else
		{
			Debug::LogError("ResourceManager: No loader registered for -> " + path);
		}

		return asset;
	}
	/// @brief Clean resources
	static void Clear();

private:
	inline static std::map<std::string, Ref<Object>> cache;
	inline static std::map<std::string, Ref<VoidCore::Assets::File>> files;
	inline static VoidCore::VPAK::AssetPakReader pakReader;
};
