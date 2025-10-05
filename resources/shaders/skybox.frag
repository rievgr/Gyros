#version 430 core
out vec4 FragmentColor;

in vec3 textureCoordinates;

layout (binding = 0) uniform samplerCube skybox;

void main() {    
    FragmentColor = vec4(texture(skybox, textureCoordinates).rgb, 1.0);
}