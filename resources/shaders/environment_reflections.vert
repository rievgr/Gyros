#version 430 core
layout (location = 0) in vec3 aPosition;
layout (location = 0) in vec2 aTextureCoordinates;

out vec2 textureCoordinates;

void main() {
    gl_Position = vec4(aPosition.xy, 0.0f, 1.0f);
    textureCoordinates = aTextureCoordinates;
}  