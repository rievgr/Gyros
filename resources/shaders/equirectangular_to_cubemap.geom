#version 430 core

layout(triangles, invocations = 6) in;
layout(triangle_strip, max_vertices = 3) out;

in VS_OUT {
	vec3 positionRaw;
} passthrough_in[];

out GS_OUT {
	vec3 position;
} gs_out;

uniform mat3 faceTransformations[6];

void main() {          
    for (int i = 0; i < 3; ++i) {
        gl_Position = gl_in[i].gl_Position;
        gl_Layer = gl_InvocationID;
        gs_out.position = faceTransformations[gl_InvocationID] * passthrough_in[i].positionRaw;
        EmitVertex();
    }

    EndPrimitive();
} 