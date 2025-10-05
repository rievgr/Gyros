#version 430 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTextureCoordinates;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in vec3 aBitangent;

out VS_OUT {
	vec3 worldPosition;
	vec2 textureCoordinates;
	mat3 TBN;
} vs_out;

uniform mat4 model;
uniform mat3 normalMatrix;
uniform mat4 cameraTransformation;

void main() {
	gl_Position = cameraTransformation * model * vec4(aPosition, 1.0);
	vs_out.worldPosition = (model * vec4(aPosition, 1.0f)).xyz;
	vs_out.textureCoordinates = aTextureCoordinates;

	vec3 T = normalize(normalMatrix * aTangent);
	vec3 N = normalize(normalMatrix * aNormal);
	vec3 B = cross(N,T);

	vs_out.TBN = mat3(T,B,N);
}