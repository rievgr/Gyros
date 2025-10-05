//Simple container class which contains 3 cubemaps, which describe an environment (skybox and IBL precomputed textures).
//Even though it simply contains pointers it defines move semantics as it supports "deep" move (the Refs in the other environment move their DATA into this ones Refs).

//I dont exaclty like this design, but texture stored separately is still part of the environment, and thus it makes sense for it to be reloaded.

#pragma once

#include "Gyros/Render/Texture/Texture.h"

namespace Gyros {

	class Environment : public Asset {
	public:
		Ref<TextureCubemap> skybox;
		Ref<TextureCubemap> irradianceMap;
		Ref<TextureCubemap> prefilteredEnvironmentMap;

		Environment(AssetHandle handle = INVALID_ASSET) : Asset(AssetType(typeid(Environment)), handle) {}

		Environment(Environment&& other) noexcept;
		Environment& operator=(Environment&& other) noexcept;
	};

}