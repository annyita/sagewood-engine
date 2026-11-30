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

#include "../include/light.glsl"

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

    vec3 diffuse = lightDirect(crntPos, normal, 1.0, nCamera.position.xyz) + vec3(0.771f, 0.755f, 1.0f) * 0.15;

    vec4 final = vec4(albedo.rgb * diffuse + emission, albedo.a);

    beginInvocationInterlockARB();
    //vxPosition vxScale
    writeToVolume(crntPos, final, vxPosition, vxScale);
    endInvocationInterlockARB();
}