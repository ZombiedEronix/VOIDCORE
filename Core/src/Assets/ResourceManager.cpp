#include "ResourceManager.hpp"
#include "Debug.h"


bool ResourceManager::MountPak(const std::string &pakPath)
{
	return pakReader.Mount(pakPath);
}

const Ref<VoidCore::Assets::File> ResourceManager::GetFile(const std::string &path, bool useCache)
{
	if (useCache && files.find(path) != files.end())
	{
		return files[path];
	}

	std::vector<uint8_t> buffer;
	bool success = pakReader.ReadFile(path, buffer);

	if (!success || buffer.empty())
	{
		Debug::LogError("ResourceManager: File is empty or failed to read -> " + path);
		return nullptr;
	}

	Ref<VoidCore::Assets::File> asset = new VoidCore::Assets::File(path, std::move(buffer));
	if (useCache)
		files[path] = asset;

	return asset;
}


void ResourceManager::Clear()
{
	cache.clear();
	files.clear();
}