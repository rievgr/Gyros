 #version 430 core

layout (location = 0) in vec3 aPosition;

out vec3 position;

void main() {
	position = vec3(aPosition.xy, 1.0);
	gl_Position = vec4(position,1.0);
}