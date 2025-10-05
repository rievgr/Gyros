#version 430 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTextureCoordinates;

out vec2 textureCoordinates;

uniform mat4 cameraView;
uniform mat4 cameraProjection;

uniform mat4 model;

void main() {
	gl_Position = cameraProjection * cameraView * model * vec4(aPosition, 1.0f);
	textureCoordinates = aTextureCoordinates;
}