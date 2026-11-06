#version 460 core

#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require

out vec4 FragColor;

in vec3 crntPos;
in vec3 color;
in vec2 texCoord;
in vec4 fragPosLight;

in vec3 Normal;
in vec3 Tangent;
in vec3 Bitangent;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_roughness;
uniform sampler2D texture_normal;
uniform sampler2D texture_emission;
uniform float emissionPowerFactor;

void main(){

	vec4 albedo = texture(texture_diffuse, texCoord);

	if (albedo.a <= 0.0) discard;

	vec3 nNormal = normalize(Normal);
	vec3 nTangent = normalize(Tangent);
	vec3 nBitangent = normalize(Bitangent);

	vec3 normalTex = normalize(texture(texture_normal, texCoord).rgb * 2.0f - 1.0f);
	mat3 nTBN = mat3(nTangent, nBitangent, nNormal);
	vec3 newNormal = normalize(nTBN * normalTex);

	
	vec3 lightDirection = vec3(1.0f, 0.75f, 0.75f);
    float diffuse = max(dot(newNormal, lightDirection), 0.0f);

	 vec3 sky = vec3(0.26f, 0.49f, 1.0f);

	vec3 gi = vec3(diffuse) + sky;
	vec3 final = albedo.rgb * gi + texture(texture_emission, texCoord).rgb * emissionPowerFactor;

	FragColor = vec4(final, 1.0f);
}
