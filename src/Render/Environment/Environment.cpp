#include "Gyros/Render/Environment/Environment.h"

namespace Gyros {

	Environment::Environment(Environment&& other) noexcept : Asset(AssetType(typeid(Environment)), other.m_handle) {
		skybox = MakeRef<TextureCubemap>(std::move(*other.skybox));
		irradianceMap = MakeRef<TextureCubemap>(std::move(*other.irradianceMap));
		prefilteredEnvironmentMap = MakeRef<TextureCubemap>(std::move(*other.prefilteredEnvironmentMap));
	}

	Environment& Environment::operator=(Environment&& other) noexcept {
		m_handle = other.m_handle;
		skybox = MakeRef<TextureCubemap>(std::move(*other.skybox));
		irradianceMap = MakeRef<TextureCubemap>(std::move(*other.irradianceMap));
		prefilteredEnvironmentMap = MakeRef<TextureCubemap>(std::move(*other.prefilteredEnvironmentMap));
		return *this;
	}
}