#version 430 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTextureCoordinates;

out vec2 texCoord;

void main() {
	gl_Position = vec4(aPosition.x, aPosition.y, 0.0f, 1.0f);
	texCoord = aTextureCoordinates.xy;
}