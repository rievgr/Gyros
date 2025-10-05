#version 430 core

in GS_OUT {
	vec3 worldPosition;
	vec2 textureCoordinates;
	mat3 TBN;
} gs_out;

layout (location = 0) out vec3 out_position;
layout (location = 1) out vec4 out_normal_roughness;
layout (location = 2) out vec4 out_baseColor_metallic;

struct MaterialProperty {
	sampler2D texture;
	vec3 value;
	bool useTexture;
};

vec3 GetProperty(in MaterialProperty property, vec2 textureCoordinates) {
	if(!property.useTexture)
		return property.value;

	return texture(property.texture, textureCoordinates).rgb;
}

uniform MaterialProperty u_baseColor;
uniform MaterialProperty u_metallic;
uniform MaterialProperty u_roughness;

uniform sampler2D normalMap;
uniform bool useNormalMap = false;

uniform int layer;

void main() {
	vec3 normalSample = 2.0 * (useNormalMap ? texture(normalMap, gs_out.textureCoordinates).xyz : vec3(0.5,0.5,1)) - vec3(1);
	vec3 normal = normalize(gs_out.TBN * normalSample);

	vec3 baseColor = GetProperty(u_baseColor, gs_out.textureCoordinates);
	float metallic = GetProperty(u_metallic, gs_out.textureCoordinates).r;
	float roughness = GetProperty(u_roughness, gs_out.textureCoordinates).r;

	out_position = gs_out.worldPosition;
	out_normal_roughness = vec4(normal, roughness);
	out_baseColor_metallic = vec4(baseColor, metallic);
}