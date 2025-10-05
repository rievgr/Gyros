#version 430 core

layout (binding = 0) uniform samplerCubeArray positionMetallicBuffer;
layout (binding = 1) uniform samplerCubeArray normalRoughnessBuffer;
layout (binding = 2) uniform samplerCubeArray baseColorEmissiveBuffer;

in vec2 textureCoordinates;

out vec4 shaderOutput;

uniform mat4 cameraView;
uniform mat4 cameraProjection;
uniform mat4 inverseCameraTransformation;
uniform vec3 cameraPosition;

uniform vec2 windowSize;

vec3 GetBufferCoordinates(vec2 textureCoordinates) {
	vec2 screenPos = vec2(
		((gl_FragCoord.x - 0.5) / windowSize.x) * 2.0 - 1.0,
		((gl_FragCoord.y - 0.5) / windowSize.y) * 2.0 - 1.0
	);

	vec4 fragPos_World_depthLess = inverseCameraTransformation * vec4(screenPos, 0,1.0);
	fragPos_World_depthLess /= fragPos_World_depthLess.w;

	return fragPos_World_depthLess.xyz - cameraPosition;
}

vec3 GetBufferCoordinates(vec3 worldPosition) {
	return normalize(worldPosition - cameraPosition);
}

uniform float marchDistance = 200.0f;
uniform float rayStep = 0.2f;
uniform float cuttoff = 0.5f;
uniform int CorrectionSteps = 0;

bool CheckCollission(vec3 rayPosition_World, float cuttoff) {
	vec3 sampledRayPosition_World = texture(positionMetallicBuffer, vec4(GetBufferCoordinates(rayPosition_World), 0)).xyz;
	float rayDistanceFromCamera = length(rayPosition_World - cameraPosition);
	float sampledDistanceFromCamera = length(sampledRayPosition_World - cameraPosition);
	
	return rayDistanceFromCamera > sampledDistanceFromCamera && rayDistanceFromCamera - sampledDistanceFromCamera < cuttoff;
}

vec4 rayMarch(vec3 fragPos_World, vec3 reflectedDir_World) {
	vec3 rayPosition_World = fragPos_World + rayStep * reflectedDir_World;
	int maxSteps = int(marchDistance / rayStep);

	for(int i = 0; i<maxSteps; i++) {
		if(CheckCollission(rayPosition_World, cuttoff)) {
			vec3 start = rayPosition_World - reflectedDir_World * rayStep;
			vec3 end = rayPosition_World;
			vec3 middle = (start+end)/2.0f;

			for(int j = 0; j<CorrectionSteps; j++) {
				middle = (start+end)/2.0f;
				if(CheckCollission(middle, 99999.0f)) {
					end = middle;
				} else {
					start = middle;
				}
			}

			return vec4(end, 1.0);
		}

		rayPosition_World += rayStep * reflectedDir_World;
	}

	return vec4(0,0,0,0);
}

void main() {
	vec3 fragBufferCoordinates = GetBufferCoordinates(textureCoordinates);

	vec4 positionMetallicSample = texture(positionMetallicBuffer, vec4(fragBufferCoordinates, 0));
	vec4 normalRoughnessSample = texture(normalRoughnessBuffer, vec4(fragBufferCoordinates, 0));

	vec3 fragPos_World = positionMetallicSample.xyz;
	vec3 fragNormal_World = normalRoughnessSample.xyz;
	float roughness = normalRoughnessSample.w;

	if(roughness != 0.0) {
		shaderOutput = vec4(1,0,1,1);
		return;
	}

	vec3 reflectedDir_World = normalize(reflect(normalize(fragPos_World - cameraPosition), normalize(fragNormal_World)));
	vec4 result = rayMarch(fragPos_World, reflectedDir_World);
	if(result.a == 0.0) {
		shaderOutput = vec4(0,0,0,0);
		return;
	}

	vec3 reflected_BaseColor = texture(baseColorEmissiveBuffer, vec4(GetBufferCoordinates(result.xyz), 1.0)).rgb;
	shaderOutput = vec4(reflected_BaseColor, 1.0);
}