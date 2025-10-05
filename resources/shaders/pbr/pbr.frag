#version 430 core

#define PI 3.14159265358979323846

//#define SHADOW_CASCADES <number of cascades>
//#define MAX_DIRECTIONAL_LIGHTS <number of max directional lights>
//#define MAX_CASCADED_SHADOW_LIGHTS <number of max cascade shadow lights>
//#define MAX_POINT_LIGHTS <number of max point lights>
//#define MAX_POINT_SHADOW_LIGHTS <number of max point lights with shadows>

in VS_OUT {
	vec3 position;
	vec2 textureCoordinates;
	mat3 TBN;
} vs_out;

out vec4 FragmentColor;

uniform sampler2D cameraPositionBuffer;

struct MaterialProperty {
	sampler2D texture;
	vec4 value;
	
	bool isTexture;
};

vec4 GetProperty(in MaterialProperty property, vec2 textureCoordinates) {
	if(property.isTexture)
		return texture(property.texture, textureCoordinates);
	return property.value;
}

uniform MaterialProperty u_baseColor;
uniform MaterialProperty u_metallic;
uniform MaterialProperty u_roughness;
uniform MaterialProperty u_ambientOcclusion;
uniform MaterialProperty u_normal;

uniform vec3 cameraPosition;
uniform mat4 cameraView;
uniform mat4 model;

//BRDF ----------------------------------------------------------------------------------------------------------------------------

vec3 FresnelSchlickRoughness(float VDotN, vec3 F0, float roughness) {
	return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(1.0 - VDotN, 5.0);
}

vec3 FresnelSchlick(float VDotH, vec3 F0) {
	return F0 + (1.0 - F0) * pow((1.0 - VDotH), 5.0);
}

float DistributionGGX(float NDotH, float alpha) {
	float denominator = (NDotH * NDotH * (alpha * alpha - 1) + 1);
	return alpha * alpha / (PI * denominator * denominator);
}

float GeometrySmith(float NDotV, float NDotL, float k) {
	float G1 = NDotV / (NDotV * (1.0 - k) + k);
	float G2 = NDotL / (NDotL * (1.0 - k) + k);
	return G1 * G2;
} 

vec3 CookTorranceBRDF(vec3 N, vec3 InvL, vec3 V, float metallic, float roughness, vec3 baseColor, vec3 F0) {
	vec3 H = normalize(V + InvL);
	float NDotV = max(dot(N,V), 0.0);
	float NDotL = max(dot(N,InvL), 0.0);
	float NDotH = max(dot(N,H), 0.0);
	float VDotH = max(dot(V,H), 0.0);

	vec3 F = FresnelSchlick(VDotH, F0);

	float alpha = roughness * roughness;
	float k = pow(alpha+1,2) / 8;

	float NDF = DistributionGGX(NDotH, alpha);
	float G = GeometrySmith(NDotV, NDotL, k);

	vec3 specular = (NDF * F * G) / (4.0 * NDotV * NDotL + 0.0001);

	vec3 kD = (vec3(1.0) - F) * (1.0 - metallic);
	vec3 diffuse = kD * (baseColor / PI);

	return diffuse + specular;
}

//IBL ----------------------------------------------------------------------------------------------------------------------------------

uniform samplerCube irradianceMap;
uniform samplerCube prefilteredEnvironmentMap;
uniform sampler2D brdfMap;
uniform uint prefilteredEnvironmentMapMips = 1;

vec3 calculateIBL(vec3 N, vec3 V, float metallic, float roughness, vec3 F0, vec3 baseColor) {
	float NDotV = max(dot(N,V), 0.0);
	float NegNDotV = max(dot(N,-V), 0.0);

	vec3 kS = FresnelSchlickRoughness(NDotV, F0, roughness);
	vec3 kD = (1.0 - kS) * (1.0 - metallic);

	vec3 diffuse = (kD * baseColor * texture(irradianceMap, N).rgb) / PI;

	vec2 brdfMapSample = texture(brdfMap, vec2(NegNDotV, roughness)).rg;
	vec3 brdf = kS * (brdfMapSample.x)+ brdfMapSample.y;

	//Might need to be reflected direction
	vec3 R = reflect(-V, N);

	vec3 prefilteredRadiance = textureLod(prefilteredEnvironmentMap, R, roughness * prefilteredEnvironmentMapMips).rgb;
	vec3 specular = prefilteredRadiance * brdf;	

	return diffuse + specular;
}

//DIRECTIONAL LIGHTS -------------------------------------------------------------------------------------------------------------------------

struct DirectionalLight {
	vec3 direction;
	vec3 radiance;
	int shadowIndex;
};

struct CascadedShadowLightData {
	mat4 lightSpaceTransformations[SHADOW_CASCADES];
	float shadowCascadePlaneDistances[SHADOW_CASCADES];
};

//TODO make dynamic
const float cameraNearPlane = 0.1f;

uniform DirectionalLight directionalLights[MAX_DIRECTIONAL_LIGHTS];
uniform CascadedShadowLightData cascadedShadowLightData[MAX_CASCADED_SHADOW_LIGHTS];
uniform uint directionalLightAmount = 0;

uniform sampler2DArray cascadedShadowMaps;

float CalculateCascadedShadowFactorUnfiltered(int shadowIndex, vec3 coords, int layer, float bias) {
	vec4 lightCoordinates = cascadedShadowLightData[shadowIndex].lightSpaceTransformations[layer] * vec4(coords, 1.0);
	vec3 projectedCoordinates = (lightCoordinates.xyz / lightCoordinates.w) * 0.5 + vec3(0.5);

	float storedDepth = texture(cascadedShadowMaps, vec3(projectedCoordinates.xy, shadowIndex * SHADOW_CASCADES + layer)).r;
	float myDepth = projectedCoordinates.z;
	
	return myDepth - bias > storedDepth ? 1.0 : 0.0;
}

float CalculateCascadedShadowFactorPCF(int shadowIndex, vec3 coords, int layer, float bias, int halfSamples, float radius) {
	float shadow = 0.0f;
	for(int i = -halfSamples; i<=halfSamples; i++) {
		for(int j = -halfSamples; j<=halfSamples; j++) {
			vec3 tangentCoordinates = transpose(vs_out.TBN) * coords + radius * (vec3(i,j, 0) / (2*halfSamples + 1));
			vec3 worldCoordinates = vs_out.TBN * tangentCoordinates;
			
			shadow += CalculateCascadedShadowFactorUnfiltered(shadowIndex, worldCoordinates, layer, bias);
		}
	}

	return shadow / ((2*halfSamples+1)*(2*halfSamples+1));
}

uniform sampler3D jitteredPCFFilter;

float CalculateCascadedShadowFactorJitteredPCF(int shadowIndex, vec3 coords, int layer, float bias, float radius) {
	int filterSizeSquared = textureSize(jitteredPCFFilter, 0).z;
	ivec2 OffsetCoordinate = ivec2(
		int(mod(gl_FragCoord.x, textureSize(jitteredPCFFilter, 0).x)),
		int(mod(gl_FragCoord.y, textureSize(jitteredPCFFilter, 0).y))
	);

	int filterSize = int(sqrt(filterSizeSquared));

	float shadow = 0.0f;

	for(int i = 0; i<filterSizeSquared; i++) {
		vec3 tangentCoordinates = transpose(vs_out.TBN) * coords + radius * vec3(texelFetch(jitteredPCFFilter, ivec3(OffsetCoordinate, i), 0).xy, 0);
		vec3 worldCoordinates = vs_out.TBN * tangentCoordinates;
		
		shadow += CalculateCascadedShadowFactorUnfiltered(shadowIndex, worldCoordinates, layer, bias);
	}

	return shadow / float(filterSizeSquared);
}

float CalculateCascadedShadow(vec3 N, vec3 L, int shadowIndex, out int layer = -1) {
	vec4 fragmentPositionViewSpace = cameraView * vec4(vs_out.position, 1.0);
	float depth = abs(fragmentPositionViewSpace.z);

	for(int i = 0; i<SHADOW_CASCADES; i++) {
		if(depth < cascadedShadowLightData[shadowIndex].shadowCascadePlaneDistances[i]) {
			layer = i;
			break;
		}
	}

	float bias = max(0.05 * (1.0 - dot(N,L)), 0.005);
	bias *= 1 / cascadedShadowLightData[shadowIndex].shadowCascadePlaneDistances[layer];

	return CalculateCascadedShadowFactorJitteredPCF(shadowIndex, vs_out.position, layer, bias, 0.1);
}

vec3 CalculateDirectionalLightContribution(vec3 N, vec3 V, float roughness, float metallic, vec3 baseColor, vec3 F0, in DirectionalLight light) {
	int layer = -1;
	float shadow = light.shadowIndex == -1 ? 0.0 : CalculateCascadedShadow(N,light.direction,light.shadowIndex, layer);
	if(shadow == 1.0) {
		return vec3(0.0);
	}

	vec3 colors[SHADOW_CASCADES];
	colors[0] = vec3(1,0,0);
	colors[1] = vec3(0,1,0);
	colors[2] = vec3(0,0,1);
	colors[3] = vec3(1,1,0);

	vec3 color = colors[layer];

	vec3 BRDF = CookTorranceBRDF(N, -light.direction, V, metallic, roughness, baseColor, F0);
	vec3 contributedRadiance = BRDF * light.radiance * max(dot(N, -light.direction), 0.0);

	return contributedRadiance * (1-shadow);

}

//POINT LIGHT ----------------------------------------------------------------------------------------------------------

struct PointLight {
	vec3 position;
	vec3 radiance;
	int shadowIndex;
};

struct PointShadowLightData {
	mat4 lightSpaceTransformations[6];
	float farPlane;
};

uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform PointShadowLightData pointShadowLightData[MAX_POINT_SHADOW_LIGHTS];
uniform uint pointLightAmount = 0;

uniform samplerCubeArray pointShadowMaps;

float CalculatePointShadowUnfiltered(in PointLight light, vec3 coords, float bias) {
	vec3 posToLight = coords - light.position;

	float depthSample = texture(pointShadowMaps, vec4(normalize(posToLight), light.shadowIndex)).r;
	depthSample *= pointShadowLightData[light.shadowIndex].farPlane;
	
	float currentDepth = length(posToLight);
	if(currentDepth > pointShadowLightData[light.shadowIndex].farPlane)
		return 0.0f;

	return (currentDepth - bias) > depthSample ? 1.0 : 0.0;
}

float CalculatePointShadowFactorPCF(in PointLight light, vec3 coords, float bias, int halfSamples, float radius) {
	float shadow = 0.0f;
	for(int i = -halfSamples; i<=halfSamples; i++) {
		for(int j = -halfSamples; j<=halfSamples; j++) {
			vec3 tangentCoordinates = transpose(vs_out.TBN) * coords + radius * (vec3(i,j, 0) / (2*halfSamples + 1));
			vec3 worldCoordinates = vs_out.TBN * tangentCoordinates;
			
			shadow += CalculatePointShadowUnfiltered(light, worldCoordinates, bias);
		}
	}

	return shadow / ((2*halfSamples+1)*(2*halfSamples+1));
}

float CalculatePointShadowFactorJitteredPCF(in PointLight light, vec3 coords, float bias, float radius) {
	int filterSizeSquared = textureSize(jitteredPCFFilter, 0).z;
	ivec2 OffsetCoordinate = ivec2(
		int(mod(gl_FragCoord.x, textureSize(jitteredPCFFilter, 0).x)),
		int(mod(gl_FragCoord.y, textureSize(jitteredPCFFilter, 0).y))
	);

	int filterSize = int(sqrt(filterSizeSquared));

	float shadow = 0.0f;
	for(int i = 0; i<filterSizeSquared; i++) {
		vec3 tangentCoordinates = transpose(vs_out.TBN) * coords + radius * vec3(texelFetch(jitteredPCFFilter, ivec3(OffsetCoordinate, i), 0).xy, 0);
		vec3 worldCoordinates = vs_out.TBN * tangentCoordinates;
		
		shadow += CalculatePointShadowUnfiltered(light, worldCoordinates, bias);
	}

	return shadow / float(filterSizeSquared);
}

float CalculatePointShadow(vec3 N, vec3 L, in PointLight light) {
	vec3 fragToLight = vs_out.position - light.position;

	float bias = mix(0.5, 1.0f, max(dot(-normalize(fragToLight), N), 0.0));
	return CalculatePointShadowFactorJitteredPCF(light, vs_out.position, bias, 0.3);
}

vec3 CalculatePointLightContribution(vec3 N, vec3 V, float roughness, float metallic, vec3 baseColor, vec3 F0, in PointLight light) {
	vec3 L = normalize(vs_out.position - light.position);
	float shadow = light.shadowIndex == -1 ? 0.0 : CalculatePointShadow(N,L,light);
	if(shadow == 1.0) {
		return vec3(0.0);
	}
	
	vec3 radiance = light.radiance / (pow(length(light.position - vs_out.position),1)+1);
	
	vec3 BRDF = CookTorranceBRDF(N, -L, V, metallic, roughness, baseColor, F0);
	vec3 contributedRadiance = BRDF * radiance * max(dot(N, -L), 0.0);
	return contributedRadiance * (1-shadow);
}

void main() {
	vec3 normalSample = 2.0 * (u_normal.isTexture ? texture(u_normal.texture, vs_out.textureCoordinates).xyz : vec3(0.5,0.5,1)) - vec3(1);
	vec3 normal = normalize(vs_out.TBN * normalSample);
	vec3 viewingDirection = normalize(cameraPosition - vs_out.position);

	vec3 baseColor = GetProperty(u_baseColor, vs_out.textureCoordinates).rgb;
	float metallic = GetProperty(u_metallic, vs_out.textureCoordinates).r;
	float roughness = GetProperty(u_roughness, vs_out.textureCoordinates).r;
	float ambientOcclusion = GetProperty(u_ambientOcclusion, vs_out.textureCoordinates).r;

	vec3 F0 = mix(vec3(0.04), baseColor, metallic);
	vec3 radiance = vec3(0,0,0);

	radiance += calculateIBL(normal, viewingDirection, metallic, roughness, F0, baseColor);

	for(uint i = 0; i < directionalLightAmount; i++) {
		radiance += CalculateDirectionalLightContribution(normal,viewingDirection,roughness,metallic,baseColor,F0,directionalLights[i]);
	}

	for(uint i = 0; i < pointLightAmount; i++) {
		radiance += CalculatePointLightContribution(normal,viewingDirection,roughness,metallic,baseColor,F0,pointLights[i]);
	}

	FragmentColor = vec4(radiance, 1.0);
}