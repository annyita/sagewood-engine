#version 460 core

#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require
#extension GL_ARB_fragment_shader_interlock : enable

layout(early_fragment_tests) in;
layout(pixel_interlock_ordered) in;


//16f rgba8 r11f_g11f_b10f
layout(rgba16f, binding = 0) uniform image3D outVX;

in vec3 crntPos;
in vec3 iNormal;
in vec3 tangent;
in vec3 bitangent;
in vec2 texCoord;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_normal;
uniform sampler2D texture_roughness;
uniform sampler2D texture_emission;
uniform float emissionPowerFactor;

uniform vec3 vxPosition;
uniform vec3 vxScale;
/**/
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
vec3 directLight(vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal){
	float shadow = 0.0f;

	float diffuse = max(dot(normal, direction), 0.0f);
	float diffuseTerm = diffuse * (1.0f - shadow);
	return diffuseTerm * colour;
}

vec3 spotLight(vec3 lightPosition, vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal){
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

    return diffuseTerm * colour;
}


vec3 pointLight(vec3 lightPosition, vec3 colour, float specularPower, float radius, vec3 position, vec3 normal){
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
    return diffuseTerm * colour;
}

vec3 lightDirect(vec3 position, vec3 normal){
    vec3 colour = vec3(0.0);

    for (int i = 0; i < lights.length(); i++){

        light cLight = lights[i];

        switch(cLight.type){
        case 0: // TYPE_POINT
            colour += pointLight(cLight.positionRadius.xyz, cLight.colourintensity.xyz, 1.0, cLight.positionRadius.w, position, normal);
        break;
        case 1: // TYPE_SPOTLIGHT
             colour += spotLight(cLight.positionRadius.xyz, cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal);
        break;
        case 2: // TYPE_DIRECTIONAL
            colour += directLight(cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal);
        break;
        }
    }

    return colour;
}


float sdBox(vec3 p, vec3 b){
    vec3 q = abs(p) - b;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0f);
}

ivec3 uvwFromCascade(vec3 gp, vec3 vxs, ivec3 resolution){
    vec3 uvw = (gp / (vxs * 2.0)) + 0.5;
    vec3 coords = uvw * vec3(resolution);
    ivec3 icoords = ivec3(floor(coords));
    return clamp(icoords, ivec3(1), resolution - ivec3(2));
}

void writeToVolume(vec3 gp, vec4 colour, vec3 position, vec3 scale){
    vec3 tp = gp - position;

     if (sdBox(tp, scale) < 0.0){
        ivec3 uvw = uvwFromCascade(tp, scale, imageSize(outVX));
        imageStore(outVX, uvw, colour);
     }
}


void main(){
    vec4 albedo   = texture(texture_diffuse, texCoord);
    vec3 emission = texture(texture_emission, texCoord).rgb * emissionPowerFactor;// * 50.0;

    mat3 nTBN = mat3(normalize(tangent), normalize(bitangent), normalize(iNormal));
	vec3 normal = normalize(nTBN * normalize(texture(texture_normal, texCoord).rgb * 2.0f - 1.0f));

    //vec3 normal = normalize(iNormal);

    vec3 diffuse = lightDirect(crntPos, normal) + vec3(0.771f, 0.755f, 1.0f) * 0.15;

    vec4 final = albedo * vec4(diffuse + emission, 1.0);

    beginInvocationInterlockARB();
    //vxPosition vxScale
    writeToVolume(crntPos, final, vxPosition, vxScale);
    endInvocationInterlockARB();
}