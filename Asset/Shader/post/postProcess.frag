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
    //#if renderer == forward
    vec3 colour = texture(renderTargetTexture , texCoord).rgb;
    //#endif
    //#if renderer == deffered
    //vec3 colour = spawnSharpenedImage(renderTargetTexture , texCoord, 0.3).rgb;
    //#endif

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