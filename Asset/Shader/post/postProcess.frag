#version 460 core

layout(location = 0) uniform sampler2D renderTargetTexture;
layout(location = 1) uniform sampler2D depthTexture;
layout(location = 2) uniform sampler2D ssaoColour;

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

// 0 = forward
// 1 = deffered
#define forward 0
#define deffered 1

#define renderer 0



vec3 ACESFilm(vec3 x) {
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return clamp((x*(a*x+b))/(x*(c*x+d)+e), 0.0, 1.0);
}

float lumaFromRGB(vec3 rgb){
    vec3 weights = vec3(0.2126, 0.7152, 0.0722);
    float luminance = dot(rgb, weights);
    return luminance;
}

vec3 rayDirfromCam(mat4 projection, mat4 view, vec2 uv){
    vec4 target = projection * vec4(uv.x, uv.y, -1.0, 1.0);
    vec3 rayDirView = normalize(target.xyz / target.w);
    vec3 rayDirWorld = normalize(mat3(view) * rayDirView);

    return normalize(rayDirWorld);
}

// Copyright 2019 Google LLC.
// SPDX-License-Identifier: Apache-2.0

// Polynomial approximation in GLSL for the Turbo colormap
// Original LUT: https://gist.github.com/mikhailov-work/ee72ba4191942acecc03fe6da94fc73f

// Authors:
//   Colormap Design: Anton Mikhailov (mikhailov@google.com)
//   GLSL Approximation: Ruofei Du (ruofei@google.com)

vec3 TurboColormap(in float x) {
    const vec4 kRedVec4 = vec4(0.13572138, 4.61539260, -42.66032258, 132.13108234);
    const vec4 kGreenVec4 = vec4(0.09140261, 2.19418839, 4.84296658, -14.18503333);
    const vec4 kBlueVec4 = vec4(0.10667330, 12.64194608, -60.58204836, 110.36276771);
    const vec2 kRedVec2 = vec2(-152.94239396, 59.28637943);
    const vec2 kGreenVec2 = vec2(4.27729857, 2.82956604);
    const vec2 kBlueVec2 = vec2(-89.90310912, 27.34824973);

    x = clamp(x, 0.0, 1.0);
    vec4 v4 = vec4( 1.0, x, x * x, x * x * x);
    vec2 v2 = v4.zw * v4.z;
    return vec3(
            dot(v4, kRedVec4)   + dot(v2, kRedVec2),
            dot(v4, kGreenVec4) + dot(v2, kGreenVec2),
            dot(v4, kBlueVec4)  + dot(v2, kBlueVec2)
    );
}

float linearizeDepth(float depth, float near, float far){
	return (2.0 * near * far) / (far + near - (depth * 2.0 - 1.0) * (far - near));
}

float logisticDepth(float depth, float near, float far, float steepness = 0.5f, float offset = 5.0f){
	float zVal = linearizeDepth(depth, near, far);
	return (1 / (1 + exp(-steepness * (zVal - offset))));
}

vec3 fogColour = vec3(0.7529f, 0.8471f, 1.0f);
//vec3 fogColour = vec3(0.95, 0.45, 0.38);
//vec3 fogColour = vec3(1.0f, 0.0f, 0.0f);

vec3 saturate(vec3 colour, float saturation){
    vec3 weights = vec3(0.2126, 0.7152, 0.0722);
    float luminance = dot(colour, weights);

    vec3 difference = colour - vec3(luminance);

    return difference * saturation + luminance;
}

vec3 spawnSharpenedImage(sampler2D image, vec2 texCoord2, float weight) {
    
    float nSharpness = weight;
    if (nSharpness <= 0.0) return texture(image, texCoord).rgb;

    vec2 texelSize = 1.0 / textureSize(image, 0);
    
    float neighbor = nSharpness * -1.0;
    float center = nSharpness * 4.0 + 1.0;
    
    return texture(image, texCoord + vec2(0, texelSize.y)).rgb * neighbor +
    texture(image, texCoord + vec2(-texelSize.x, 0)).rgb * neighbor +
    texture(image, texCoord).rgb * center +
    texture(image, texCoord + vec2(texelSize.x, 0)).rgb * neighbor +
    texture(image, texCoord + vec2(0, -texelSize.y)).rgb * neighbor;
}



void main(){
    #if renderer == forward
    vec3 colour = texture(renderTargetTexture , texCoord).rgb;
    #endif
    #if renderer == deffered
    vec3 colour = spawnSharpenedImage(renderTargetTexture , texCoord, 0.3).rgb;
    #endif

    float depth = texture(depthTexture, texCoord).r;
    float ssao = texture(ssaoColour, texCoord).r;

    // apply fog
    //float lDepth = logisticDepth(depth, 0.1, 1000.0, 0.1, 200);

    //vec2 uv = (texCoord - 0.5) * 2.0;
    //vec3 rd = rayDirfromCam(nCamera.invProjection, nCamera.invView, uv);
    //float blend = clamp(rd.y * 2.0, 0.0, 1.0);

    //vec3 combined = mix(colour * ssao, fogColour, mix(lDepth, 0.0, blend));

    #if renderer == forward
    vec3 combined = colour * ssao; // ;//
    //vec3 combined = saturate(colour * ssao, 1.0);
    #endif
    #if renderer == deffered
    vec3 combined = colour;
    #endif



    vec3 aces = pow(ACESFilm(combined * 0.7), vec3(2.2)); // conversion to linear
    //vec3 aces = pow(combined * 0.7, vec3(2.2)); // conversion to linear

    vec3 correctedColour = pow(aces, vec3(1.0 / 2.2)); // conversion back to hdr but with gamma control

    //FragColor.rgb = vec3(ssao);
    FragColor.rgb = correctedColour;
    //FragColor.rgb = TurboColormap(lumaFromRGB(combined) * 0.1);
}