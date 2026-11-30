#version 460 core

#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require

layout(location = 0) uniform sampler2D gAlbedo;
layout(location = 1) uniform sampler2D gNormal;
layout(location = 2) uniform sampler2D gDepth;
layout(location = 3) uniform sampler2D gPosition;
layout(location = 4) uniform sampler2D gArm;
layout(location = 5) uniform sampler2D gEmission;
layout(location = 6) uniform sampler2D ssao;

// temporary
//layout(location = 6) uniform sampler3D vxVolume;


out vec4 FragColor;
in vec2 texCoord;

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

layout (std140, binding = 0) uniform general {
	float time;
	float priorTime;
	float deltatime; 
	int frame; 
    uvec2 blueNoiseHandle; // uint64_t
    uvec2 bayerMatrixHandle; // uint64_t
} generalData;

#include "../include/light.glsl"
#include "../include/raytrace.glsl"
#include "../include/depth.glsl"

uniform samplerCube skybox;
//uniform vec3 vxPosition;
//uniform vec3 vxScale;

#define cascades 4

uniform sampler3D albedoVolumes[cascades];
uniform vec4 positionScales[cascades];

float lowestRoughnessIBL = 0.0;

// (thanks learnopengl)
float GeometrySchlickGGX(float NdotV, float roughness){
    float a = roughness;
    float k = (a * a) / 2.0;

    float nom   = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / max(denom, 0.0001);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness){
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

vec3 quatTransform( vec4 q, vec3 p ){
    return p + 2.*cross( q.xyz, cross( q.xyz, p ) + q.w*p );
}

vec3 metRough(vec3 albedo, vec3 iNormal, vec3 viewVector, out vec3 nFer, out float nMet, out vec3 irradiance, vec3 ARM){
    // textures
    vec3 metallicRoughness = ARM; // metalic
    float rough = metallicRoughness.g; // g
    float met =  metallicRoughness.b; // b
    nMet = met;

    // vectors
    vec3 n = normalize(iNormal);
    vec3 v = normalize(viewVector);
    vec3 r = reflect(-v, n);
    float nDotV = max(dot(n, v), 0.0001);

    // LOD based Roughness (irradiance probes);
    float maxLod = float(textureQueryLevels(skybox) - 1);
    float lod = max(min(rough * maxLod, 10.0), lowestRoughnessIBL);

    vec3 reflectionColour = textureLod(skybox, r, lod).rgb;
    irradiance = textureLod(skybox, n, maxLod).rgb;

    // fresnel
    vec3 F0 = mix(vec3(0.04f), albedo, met);
    nFer = F0;
    vec3 F = F0 + (max(vec3(1.0 - rough), F0) - F0) * pow(clamp(1.0 - nDotV, 0.0, 1.0), 5.0);

    // visibility factor 
    float G = GeometrySmith(n, v, r, rough);
    return reflectionColour * F * G;
}

void Reflect(vec3 albedo, vec3 iNormal, vec3 viewVector, out vec3 diffuse, out vec3 specular, vec3 ARM){
        float met = 0;
        vec3 nF = vec3(0.0f);
        vec3 irradiance = vec3(0.0f);
        specular = metRough(albedo,iNormal,viewVector, nF, met, irradiance, ARM);

        vec3 nDiffuse = vec3(0.0f);
        nDiffuse = albedo * (1.0f - nF);
        nDiffuse *= (1.0f - met);

        diffuse = irradiance * nDiffuse;
        //diffuse = nDiffuse;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) { return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0); }

float sdBox(vec3 p, vec3 b){
    vec3 q = abs(p) - b;
    return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0f);
}

vec3 texture3DUVW(vec3 p, vec3 s){
    return (p / (s* 2.0)) + 0.5;
}

vec3 skycolour = vec3(0.471f, 0.655f, 1.0f) * 0.5;

int sampleCascadeIndex(vec3 p){
    for (int i = 0; i < cascades; i++ ){
        float bd = sdBox(p - positionScales[i].xyz, vec3(positionScales[i].w) * 0.5);
        if (bd > 0.0 || bd > -1.0 && bd < 0.0) continue;

        return i;
    }
    return -1;
}

vec4 traceCone(vec3 ro, vec3 rd, float aperture, float maxDist){
    vec3 accumColor = vec3(0.0f);
    float accumAlpha = 0.0f;

    int startingCascadeInd = sampleCascadeIndex(ro);

    if (startingCascadeInd == -1) {
        
        return vec4(skycolour, 0.0);
    }


    // temporary
    float voxelSize0 = positionScales[startingCascadeInd].w / float(textureSize(sampler3D(albedoVolumes[startingCascadeInd]), 0).x );

    float t = voxelSize0 * 5.0;
    //int steps = 0;  && steps < 1024
    while (t < maxDist && accumAlpha < 0.95){
        //steps++;

        vec3 pos = ro + rd * t;
        float coneDiameter = max(voxelSize0, 2.0 * t * aperture);

        vec4 sampleVal = vec4(0.0);
        bool inBounds = false;

        for (int i = 0; i < cascades; i++){
            vec3 scale = vec3(positionScales[i].w);
            vec3 gp = pos - positionScales[i].xyz;

            float res = float(textureSize(sampler3D(albedoVolumes[i]), 0).x);
            float vxSize  = positionScales[i].w / res;

            if (all(lessThan(abs(gp), scale * 0.5 - vxSize))){
                float lod = max(0.0, log2(coneDiameter / vxSize));

                if (lod <= 3.0 || i == 3){
                    vec3 uvw = (gp / (scale * 2.0)) + 0.5;
                    sampleVal = textureLod(sampler3D(albedoVolumes[i]), uvw, lod);
                    inBounds = true;
                    break;
                }

            }
        }

        if (!inBounds) break;

        float weight = (1.0 - accumAlpha);
        accumColor += weight * sampleVal.rgb;
        accumAlpha += weight * sampleVal.a;

        t += coneDiameter * 0.5;
    }
        float skyVisability = max(0.0, 1.0 - accumAlpha);
        if (skyVisability > 0.001){ 
            accumColor += skyVisability * skycolour;
        }

    return vec4(accumColor, accumAlpha);
}

//vec3 fogColour = vec3(0.7529f, 0.8471f, 1.0f);
//vec3 fogColour = vec3(0.95, 0.45, 0.38);
//vec3 fogColour = vec3(1.0f, 0.0f, 0.0f);

vec3 fresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness){ return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0); }
void main(){
	vec4 albedo = texture(gAlbedo, texCoord);
	vec3 normal = texture(gNormal, texCoord).rgb;
    float depth  = texture(gDepth, texCoord).r;
	vec3 position = texture(gPosition, texCoord).rgb;
	vec3 arm = texture(gArm, texCoord).rgb;
	vec3 emission = texture(gEmission, texCoord).rgb;
	float ao = texture(ssao, texCoord).r;
    vec3 ambient = vec3(0.771f, 0.755f, 1.0f) * 0.15;

    //arm.g = 0.0;
    //arm.b = 1.0;

    if (depth > 0.9999) discard;

    vec3 viewDirection = normalize(nCamera.position.xyz - position);
    vec3 reflectionVector = reflect(-viewDirection, normal);

    vec2 uv = (texCoord - 0.5) * 2.0;
    vec3 rd = rayDirfromCam(nCamera.invProjection, nCamera.invView, uv);

    vec3 ro = position;// + normal * 0.5;

    float r = clamp(arm.g, 0.04, 1.0);
    float halfAngle = mix(0.017, 0.65, r * r);

    vec3 F0 = mix(vec3(0.04), albedo.rgb, arm.b);
    vec3 Fresnel = fresnelSchlickRoughness(max(dot(normal, viewDirection), 0.0), F0, arm.g);

    vec3 vxReflection = traceCone(ro, reflectionVector, tan(halfAngle), 160.0f).rgb * Fresnel;

    //FragColor.rgb = vxReflection;
    //FragColor.rgb = traceCone(nCamera.position.xyz, rd, 0.01, 160.0f).rgb;

    //return;
	/**/
	



    //vec3 gi = vec3(0.15) * ao;

	vec3 gi = (lightDirect(position, normal, arm.g, nCamera.position.xyz) + ambient) * ao;
    //float maxLod = float(textureQueryLevels(skybox) - 1);
    //float lod = arm.g * maxLod;
    //lod = min(lod, 10.0);

    //vec3 specular = vec3(0.0f);
    //vec3 diffuse  = vec3(0.0f);
	//vec3 reflectionDirection = reflect(viewDirection, normal);
	//vec3 specular = textureLod(skybox, reflectionDirection, lod).rgb; //

    //Reflect(albedo.rgb, normal, viewDirection, diffuse, specular, arm);

    //vec3 reflections = diffuse + specular;

    vec3 colour = albedo.rgb * gi + vxReflection + emission;

    // apply fog
    float lDepth = logisticDepth(depth, 0.1, 1000.0, 0.1, 100);
    float blend = clamp(rd.y * 2.0, 0.0, 1.0);

    FragColor.rgb = mix(colour, skycolour, mix(lDepth, 0.0, blend));

    //FragColor.rgb = colour;
    //FragColor.rgb = albedo.rgb * gi + emission;
    //FragColor.rgb = normalize(normal) * 0.5 + 0.5;
}