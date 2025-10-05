#version 430 core

#define PI 3.14159265359

in vec3 rotatedPosition;
out vec4 FragmentColor;

layout (binding = 0) uniform samplerCube radianceCubemap;
uniform int samples;
uniform float roughness;
uniform float maxRadianceValue = 5000;

float RadicalInverse_VdC(uint bits) {
    bits = (bits << 16u) | (bits >> 16u);
    bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
    bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
    bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
    bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);
    return float(bits) * 2.3283064365386963e-10;
}

vec2 Hammersley(uint i, uint N) {
    return vec2(float(i)/float(N), RadicalInverse_VdC(i));
} 

float DistributionGGX(float NDotH, float alpha) {
	float denominator = (NDotH * NDotH * (alpha * alpha - 1) + 1);
	return alpha * alpha / (PI * denominator * denominator);
}

vec3 ImportanceSampleHalfwayGGX(vec2 uniformSample, vec3 N, float a) {    
    float phi = 2 * PI * uniformSample.x;
    float cosTheta = sqrt((1 - uniformSample.y) / (uniformSample.y * (a*a - 1) + 1));
    float sinTheta = sqrt(1 - cosTheta * cosTheta);

    vec3 H = vec3(
        cos(phi) * sinTheta,
        sin(phi) * sinTheta,
        cosTheta
    );

    vec3 up = abs(N.z) < 0.999 ? vec3(0,0,1) : vec3(1,0,0);
    vec3 tangent = normalize(cross(up, N));
    vec3 bitangent = cross(N, tangent);

    return tangent * H.x + bitangent * H.y + N * H.z;
}

void main() {
    vec3 N = normalize(rotatedPosition);
    N.y *= -1;

    vec3 V = N;

    vec3 prefilteredRadiance = vec3(0.0);
    float totalWeight = 0.0;

    for(int i = 0; i<samples; i++) {
        vec2 uniformSample = Hammersley(i, samples);
        vec3 H = ImportanceSampleHalfwayGGX(uniformSample, N, roughness*roughness);

        vec3 L = normalize(2.0 * max(dot(V,H),0.0) * H - V);

        float HDotV = max(dot(H,V), 0.0);
        float NDotH = max(dot(H,N), 0.0);

        float weight = max(dot(N, L), 0.0);
        if(weight > 0.0) {
           float D = DistributionGGX(NDotH, roughness);
           float pdf = (D * NDotH / (4.0 * HDotV)) + 0.0001;

           float resolution = textureSize(radianceCubemap, 0).x;
           float saTexel = 4.0 * PI / (6.0 * resolution * resolution);
           float saSample = 1.0 / (float(samples) * pdf + 0.0001);
           float mipLevel = roughness == 0.0 ? 0.0 : 0.5 * log2(saSample / saTexel);

           vec3 radiance = textureLod(radianceCubemap, L, mipLevel).rgb * weight;
            
           totalWeight += weight;
           prefilteredRadiance += radiance; 
        }
    }

    FragmentColor = vec4(clamp(prefilteredRadiance / totalWeight, 0.0, maxRadianceValue), 1.0);
}