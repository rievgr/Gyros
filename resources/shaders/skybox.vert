#version 430 core
layout (location = 0) in vec3 aPosition;

out vec3 textureCoordinates;

uniform mat4 cameraView;
uniform mat4 cameraProjection;

void main() {
    textureCoordinates = aPosition;
    gl_Position = cameraProjection * mat4(mat3(cameraView)) * vec4(aPosition, 1.0);
}  