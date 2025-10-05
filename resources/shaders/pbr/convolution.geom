#version 430 core

layout(triangles, invocations = 6) in;
layout(triangle_strip, max_vertices = 3) out;

in vec3 position[];
out vec3 rotatedPosition;

uniform mat3 faceTransformations[6];

void main() {          
    for (int i = 0; i < 3; ++i) {
        gl_Position = gl_in[i].gl_Position;
        gl_Layer = gl_InvocationID;
        rotatedPosition = faceTransformations[gl_InvocationID] * position[i];
        EmitVertex();
    }

    EndPrimitive();
} 