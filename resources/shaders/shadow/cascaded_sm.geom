#version 430 core

//#define SHADOW_CASCADES <number of cascades>

layout(triangles, invocations = SHADOW_CASCADES) in;
layout(triangle_strip, max_vertices = 3) out;

uniform int lightIndex;
uniform mat4 lightSpaceMatrices[SHADOW_CASCADES];
    
void main() {          
    int layer = SHADOW_CASCADES * lightIndex + gl_InvocationID;
    for (int i = 0; i < 3; ++i) {
        gl_Position = lightSpaceMatrices[gl_InvocationID] * gl_in[i].gl_Position;
        gl_Layer = layer;
        EmitVertex();
    }
    EndPrimitive();
} 