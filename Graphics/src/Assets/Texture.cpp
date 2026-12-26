#include "Texture.hpp"
#include <stb_image.h>
#include "Debug.h"
using namespace VoidCore::RHI;

static VoidCore::RHI::VRef<ISampler> s_defaultSampler;
static Ref<Texture> s_whiteTexture;

Ref<Texture> Texture::GetWhiteTexture()
{
	if (!s_whiteTexture)
	{
		uint8_t white[4] = {255, 255, 255, 255};
		s_whiteTexture = new Texture(white, 1, 1, "WhiteTexture", false);
	}
	return s_whiteTexture;
}

static ISampler *DefaultSampler()
{
	if (!s_defaultSampler)
	{
		SamplerDesc sd; // linear + repeat
		sd.debugName = "DefaultLinearRepeat";
		s_defaultSampler = GetDevice().CreateSampler(sd);
	}
	return s_defaultSampler.get();
}

ISampler *Texture::GetSampler() const
{
	return sampler ? sampler.get() : DefaultSampler();
}

Texture::Texture(const uint8_t *rawPixels, int width, int height, const char *debugName, bool srgb)
{
	widthTexture = width;
	heightTexture = height;

	TextureDesc d;
	d.width = static_cast<uint32_t>(width);
	d.height = static_cast<uint32_t>(height);
	d.mipLevels = 0;
	d.format = srgb ? Format::RGBA8_SRGB : Format::RGBA8_UNORM;
	d.usage = TextureUsage::Sampled;
	d.initialData = rawPixels;
	d.debugName = debugName;
	texture = GetDevice().CreateTexture(d);
}

Texture::Texture(const uint8_t *fileData, size_t dataSize, const char *debugName, bool srgb)
{
	stbi_set_flip_vertically_on_load(true);
	int channels = 0;
	unsigned char *pixels = stbi_load_from_memory(
		fileData, static_cast<int>(dataSize), &widthTexture, &heightTexture, &channels, 4);

	unsigned char whitePixel[4] = {255, 255, 255, 255};
	const void *data = pixels ? static_cast<const void *>(pixels) : static_cast<const void *>(whitePixel);
	if (!pixels)
	{
		Debug::LogError("Failed to decode texture: ", debugName);
		widthTexture = 1;
		heightTexture = 1;
	}

	TextureDesc d;
	d.width = static_cast<uint32_t>(widthTexture);
	d.height = static_cast<uint32_t>(heightTexture);
	d.mipLevels = 0;
	d.format = srgb ? Format::RGBA8_SRGB : Format::RGBA8_UNORM;
	d.usage = TextureUsage::Sampled;
	d.initialData = data;
	d.debugName = debugName;
	texture = GetDevice().CreateTexture(d);

	if (pixels)
		stbi_image_free(pixels);
}

Texture::Texture(const char *filename, bool srgb)
{
	stbi_set_flip_vertically_on_load(true);

	int channels = 0;
	unsigned char *pixels = stbi_load(filename, &widthTexture, &heightTexture, &channels, 4);

	unsigned char whitePixel[4] = {255, 255, 255, 255};
	const void *data = pixels;
	if (!pixels)
	{
		Debug::LogError("Texture not found, using 1x1 white: ", filename);
		widthTexture = 1;
		heightTexture = 1;
		data = whitePixel;
	}

	TextureDesc d;
	d.width = static_cast<uint32_t>(widthTexture);
	d.height = static_cast<uint32_t>(heightTexture);
	d.mipLevels = 0;
	d.format = srgb ? Format::RGBA8_SRGB : Format::RGBA8_UNORM;
	d.usage = TextureUsage::Sampled;
	d.initialData = data;
	d.debugName = filename;
	texture = GetDevice().CreateTexture(d);

	if (pixels)
		stbi_image_free(pixels);
}
