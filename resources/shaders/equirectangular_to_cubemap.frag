#version 430 core

in GS_OUT {
	vec3 position;
} gs_out;

out vec4 FragmentColor;

layout (binding = 0) uniform sampler2D equirectangular;

vec2 GetTextureCoordinates(vec3 cubeMapDirection) {
    vec2 coords = vec2(atan(cubeMapDirection.z, cubeMapDirection.x), asin(cubeMapDirection.y));
    coords *= vec2(0.1591, 0.3183);
    coords += 0.5;

    return coords;
}

void main() {
    FragmentColor = vec4(clamp(texture(equirectangular, GetTextureCoordinates(normalize(gs_out.position))).rgb, 0.0, 50.0), 1.0);
}