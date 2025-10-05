#version 430 core

in vec2 texCoord;
layout (location = 0) out vec4 color;

layout (binding = 0) uniform sampler2D srcTexture;

uniform float exposure = 1.0f;
uniform float gamma = 2.2f;

vec3 toneMapAndGammaCorrect(vec3 color) {
	vec3 toneMapped = vec3(1.0) - exp(-color * exposure);
	vec3 gammaCorrected = pow(toneMapped, vec3(1.0 / gamma));
	return gammaCorrected;
}

void main() {
    color = vec4(toneMapAndGammaCorrect(texture(srcTexture, vec2(texCoord.x, 1 -texCoord.y)).rgb), 1);
}