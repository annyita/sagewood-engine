#version 460 core

layout(location = 0) uniform sampler2D renderTargetTexture;
layout(location = 1) uniform sampler2D depthTexture;
//layout(location = 2) uniform sampler2D ssaoColour;
layout(location = 2) uniform sampler2D hcolour;
layout(location = 3) uniform sampler2D gVelocity;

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

vec3 colourClamp(int radius, vec3 colour){
    vec3 minColour = vec3(9999.0);
    vec3 maxColour = vec3(-9999.0);

    vec2 screenSize = textureSize(renderTargetTexture, 0);
    vec2 texelSize = 1.0 / screenSize;

    for(int x = -radius; x <= radius; ++x){
        for(int y = -radius; y <= radius; ++y){
            // texcoords
            vec2 neighbourCoords = vec2(texCoord) + vec2(x, y);
            //neighbourCoords = clamp(neighbourCoords, vec2(0, 0), sreenSize - 1);

            vec2 offset = vec2(x, y) * texelSize;
            vec3 neighbourColour = texture(renderTargetTexture, texCoord + offset).rgb;
            // min and max screencolours in radius*radius
            minColour = min(minColour, neighbourColour);
            maxColour = max(maxColour, neighbourColour);
        }
    }

    return clamp(colour, minColour, maxColour);
}

void main(){
    vec3 colour = texture(renderTargetTexture, texCoord).rgb;
    float depth = texture(depthTexture, texCoord).r;
    highp vec2 velocity = texture(gVelocity, texCoord).rg;

    vec2 historyCoords = texCoord - velocity;

    if (any(lessThan(historyCoords, vec2(0.0))) || any(greaterThan(historyCoords, vec2(1.0)))){
        FragColor.rgb = colour;
        return;
    }
    
    vec3 prevColour = texture(hcolour, historyCoords).rgb;
    vec3 prevColourClamped = colourClamp(1, prevColour);

    FragColor.rgb = mix(colour, prevColourClamped, 0.9);
}