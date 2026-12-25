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
	if (!pakReader.ReadFile(path, buffer))
	{
		std::ifstream diskFile(path, std::ios::binary | std::ios::ate);
		if (!diskFile.is_open())
			return nullptr;

		std::streamsize size = diskFile.tellg();
		if (size > 0)
		{
			diskFile.seekg(0, std::ios::beg);
			buffer.resize(static_cast<size_t>(size));
			diskFile.read(reinterpret_cast<char *>(buffer.data()), size);
		}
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