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

struct light {
	vec4 colourintensity; // 16 (colour + intensity)
	vec4 positionRadius; // 32
	vec4 direction; // 48
	float attenuation; // 52
	float pad; // 56
	float pad2; // 60
	int type; // 64
};

layout(std430, binding = 0) buffer lightBuffer {
    light lights[];
};


// gonna use phong blin & lamertion
vec3 directLight(vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal, float roughness){
	float shadow = 0.0f;

	float diffuse = max(dot(normal, direction), 0.0f);
	float diffuseTerm = diffuse * (1.0f - shadow);

	float specular = 0.0f;
	if (diffuse != 0.0f){
	    //vec3 reflectionDirection = reflect(-direction, normal);
        vec3 viewDirection = normalize(nCamera.position.xyz - position);
        vec3 halfwayVec = normalize(viewDirection + direction);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

		return ( diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) ) * colour;
	}

	return diffuseTerm * colour;
}

vec3 spotLight(vec3 lightPosition, vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal, float roughness){
    // controls how big the area that is lit up is
    float outerCone = 0.90f;
    float innerCone = 0.95f;

    // ambient lighting
    //float ambient = 0.0f;

    float shadow = 0.0;

    vec3 lightDirection = normalize(lightPosition - position);
    float diffuse = max(dot(normal, lightDirection), 0.0f);

    // calculates the intensity of the crntPos based on its angle to the center of the light cone
    float angle = dot(direction, -lightDirection); // direction
    float inten = clamp( (angle - outerCone) / (innerCone - outerCone), 0.0f, 1.0);

    float diffuseTerm = (diffuse * (1.0f - shadow) * inten + 0.0f);

    float specular = 0.0f;
    if (diffuse != 0.0f){
        vec3 viewDirection = normalize(nCamera.position.xyz - position);
        //vec3 reflectionDirection = reflect(-lightDirection, normal);

        vec3 halfwayVec = normalize(lightDirection + viewDirection);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

        return (diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) * inten) * colour;
    }

    return diffuseTerm * colour;
}


vec3 pointLight(vec3 lightPosition, vec3 colour, float specularPower, float radius, vec3 position, vec3 normal, float roughness){
    float shadow = 0.0;

    vec3 lightVec = lightPosition - position;

    // intensity of light with respect to distance
    float dist = length(lightVec);
    float a = 3.00f;
    float b = 0.70f;
    float inten = 1.0f / (a * dist * dist + b * dist + 1.0) * radius;

    // ambient lighting
    //float ambient = 0.0f;

    vec3 lightDirection = normalize(lightVec);
    float diffuse = max(dot(normal, lightDirection), 0.0f);
    float diffuseTerm = (diffuse * (1.0f - shadow) * inten + 0.0f);

    float specular = 0.0f;
    if (diffuse != 0.0f){
        // specular lighting
        //float specularLight = 0.50f;
        vec3 viewDirection = normalize( nCamera.position.xyz - position);
        //vec3 reflectionDirection = reflect(-lightDirection, normal);

        vec3 halfwayVec = normalize(lightDirection + viewDirection);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

    return (diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) * inten) * colour;
    }
    return diffuseTerm * colour;
}

vec3 lightDirect(vec3 position, vec3 normal, float roughness){
    vec3 colour = vec3(0.0);

    for (int i = 0; i < lights.length(); i++){

        light cLight = lights[i];

        switch(cLight.type){
        case 0: // TYPE_POINT
            colour += pointLight(cLight.positionRadius.xyz, cLight.colourintensity.xyz, 1.0, cLight.positionRadius.w, position, normal, roughness);
        break;
        case 1: // TYPE_SPOTLIGHT
             colour += spotLight(cLight.positionRadius.xyz, cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal, roughness);
        break;
        case 2: // TYPE_DIRECTIONAL
            colour += directLight(cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal, roughness);
        break;
        }
    }

    return colour;
}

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

	vec3 gi = lightDirect(crntPos, normal, arm.g) + ambient;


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
