 #version 430 core

layout (location = 0) in vec3 aPosition;

out VS_OUT {
	vec3 positionRaw;
} vs_out;

void main() {
	vec3 translatedVertex = vec3(aPosition.xy, 1.0);

	gl_Position = vec4(translatedVertex,1.0);
	vs_out.positionRaw = translatedVertex;
}