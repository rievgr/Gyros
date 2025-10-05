#version 430 core

#define PI 3.14159265359

in vec3 rotatedPosition;
out vec4 FragmentColor;

layout (binding = 0) uniform samplerCube radianceCubemap;
uniform float integrationStep = 0.025;
uniform float maxRadianceValue = 100000000;

void main() {
	vec3 irradiance = vec3(0.0);  

    vec3 normal = normalize(rotatedPosition);
    normal.y *= -1;

    vec3 right = normalize(cross(vec3(0.0, 1.0, 0.0), normal));
    vec3 up = normalize(cross(normal, right));

    float nrSamples = 0.0; 
    for(float phi = 0.0; phi < 2.0 * PI; phi += integrationStep) {
        for(float theta = 0.0; theta < 0.5 * PI; theta += integrationStep) {
            vec3 tangentSample = vec3(sin(theta) * cos(phi),  sin(theta) * sin(phi), cos(theta));
            vec3 worldSample = right * tangentSample.x + up * tangentSample.y + normal * tangentSample.z;

            vec3 weightedSample = texture(radianceCubemap, worldSample).rgb * cos(theta) * sin(theta);
            irradiance += weightedSample;
            nrSamples++;
        }
    }

    irradiance = clamp(irradiance * (1.0 / float(nrSamples)), 0.0, maxRadianceValue);
	FragmentColor = vec4(irradiance, 1.0);
}