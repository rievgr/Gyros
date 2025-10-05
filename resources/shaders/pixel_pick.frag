#version 430 core

out uvec2 FragmentColor;

uniform uint u_red;
uniform uint u_green;

void main() {
	FragmentColor = uvec2(1,0);
}