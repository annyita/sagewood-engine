#version 460 core

#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require

out vec4 FragColor;

in vec3 crntPos;
in vec3 color;
in vec2 texCoord;
in vec4 fragPosLight;

in vec3 iNormal;
in vec3 Tangent;
in vec3 Bitangent;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_roughness;
uniform sampler2D texture_normal;
uniform sampler2D texture_emission;
uniform float emissionPowerFactor;

uniform samplerCube skybox;

layout (std140, binding = 1) uniform camera {
    mat4 camMatrix;
    mat4 prevCamMatrix;
    mat4 invProjection;
    mat4 projection;
    mat4 prevProjection;
    mat4 invPrevProjection;
	mat4 invView;
    mat4 view;
    mat4 prevView;
    mat4 invPrevView;
	vec4 position;
    vec4 orientation;
	vec2 scaledCurrentJitter;
    vec2 scaledPreviousJitter;
} nCamera;

#include "include/light.glsl"

void main(){

	vec4 albedo = texture(texture_diffuse, texCoord);

	if (albedo.a <= 0.0) discard;

	vec3 nNormal = normalize(iNormal);
	vec3 nTangent = normalize(Tangent);
	vec3 nBitangent = normalize(Bitangent);

	vec3 normalTex = normalize(texture(texture_normal, texCoord).rgb * 2.0f - 1.0f);
	mat3 nTBN = mat3(nTangent, nBitangent, nNormal);
	vec3 normal = normalize(nTBN * normalTex);

	vec3 arm = texture(texture_roughness, texCoord).rgb;
	
	vec3 lightDirection = vec3(1.0f, 0.75f, 0.75f);
    float diffuse = max(dot(normal, lightDirection), 0.0f);

    vec3 ambient = vec3(0.771f, 0.755f, 1.0f) * 0.15;

	vec3 gi = lightDirect(crntPos, normal, arm.g, nCamera.position.xyz) + ambient;

	float maxLod = float(textureQueryLevels(skybox) - 1);
    float lod = arm.g * maxLod;
    lod = min(lod, 10.0);

	vec3 viewDirection = normalize(nCamera.position.xyz - crntPos);
	vec3 reflectionDirection = reflect(-viewDirection, normal);
	vec3 specular = textureLod(skybox, reflectionDirection, lod).rgb * 0.1; //

	vec3 final = albedo.rgb * gi + specular + texture(texture_emission, texCoord).rgb * emissionPowerFactor; // bugged to zero, needs fixing
	//vec3 final = albedo.rgb * gi + texture(texture_emission, texCoord).rgb * emissionPowerFactor; // bugged to zero, needs fixing
	//vec3 final = albedo.rgb;

	FragColor = vec4(final, 1.0f);
}
