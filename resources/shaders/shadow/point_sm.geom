#version 430 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 18) out;

uniform int lightIndex;
uniform mat4 lightSpaceMatrices[6];

out vec3 position;
    
void main() {          
    for(int face = 0; face < 6; face++) {
        gl_Layer = 6 * lightIndex + face;
        for (int i = 0; i < 3; i++) {
            position = gl_in[i].gl_Position.xyz;
            gl_Position = lightSpaceMatrices[face] * gl_in[i].gl_Position;
            EmitVertex();
        }
        EndPrimitive();
    }
} 