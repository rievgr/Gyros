#version 430 core

in vec3 position;

uniform vec3 lightPosition;
uniform float farPlane;

void main() {
    gl_FragDepth = length(position.xyz - lightPosition) / farPlane;
}  