#version 430 core

in vec2 textureCoordinates;

out vec4 FragmentColor;

struct MaterialProperty {
	sampler2D texture;
	vec4 value;
	
	bool isTexture;
};

vec4 GetProperty(in MaterialProperty property, vec2 textureCoordinates) {
	if(property.isTexture)
		return texture(property.texture, textureCoordinates);
	return property.value;
}

uniform MaterialProperty u_color;

void main() {
	FragmentColor = vec4(GetProperty(u_color, textureCoordinates).rgb, 1.0);
}