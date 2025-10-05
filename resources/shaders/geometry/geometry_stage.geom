#version 430 core

layout(triangles, invocations = 6) in;
layout(triangle_strip, max_vertices = 3) out;

in VS_OUT {
    vec3 worldPosition;
    vec2 textureCoordinates;
    mat3 TBN;
} passthrough_in[];

out GS_OUT {
    vec3 worldPosition;
    vec2 textureCoordinates;
    mat3 TBN;
} gs_out;

uniform mat4 faceViews[6];
uniform mat4 projection;

uniform int layer;

void main() {          
    for (int i = 0; i < 3; ++i) {
        gl_Layer = gl_InvocationID;//6 * layer + gl_InvocationID;

        gl_Position = projection * faceViews[gl_InvocationID] * gl_in[i].gl_Position;
        gs_out.worldPosition = passthrough_in[i].worldPosition;
        gs_out.textureCoordinates = passthrough_in[i].textureCoordinates;
        gs_out.TBN = passthrough_in[i].TBN;
        EmitVertex();
    }

    EndPrimitive();
} 