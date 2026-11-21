#version 460 core

layout(location = 0) uniform sampler2D renderTargetTexture;
layout(location = 1) uniform sampler2D depthTexture;
layout(location = 2) uniform sampler2D ssaoColour;
layout(location = 3) uniform sampler2D hcolour;
layout(location = 4) uniform sampler2D gVelocity;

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
            vec3 neighbourColour = texture(renderTargetTexture, texCoord + offset).rgb * texture(ssaoColour, texCoord + offset).r;;
            //vec3 neighbourColour = vec3(texture(ssaoColour, texCoord + offset).r);
            // min and max screencolours in radius*radius
            minColour = min(minColour, neighbourColour);
            maxColour = max(maxColour, neighbourColour);
        }
    }

    return clamp(colour, minColour, maxColour);
}

vec3 rayDirfromCam(mat4 projection, mat4 view, vec2 uv){
    vec4 target = projection * vec4(uv.x, uv.y, -1.0, 1.0);
    vec3 rayDirView = normalize(target.xyz / target.w);
    vec3 rayDirWorld = normalize(mat3(view) * rayDirView);

    return normalize(rayDirWorld);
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


void main(){
    vec3 colour = texture(renderTargetTexture, texCoord).rgb;
    float depth = texture(depthTexture, texCoord).r;
    float ssao = texture(ssaoColour, texCoord).r;
    highp vec2 velocity = texture(gVelocity, texCoord).rg;

    vec2 historyCoords = texCoord - velocity;
    
    
    //FragColor.rg = velocity * 50.0;
    //return;
    // apply fog
    //float lDepth = logisticDepth(depth, 0.1, 1000.0, 0.1, 200);

    //vec2 uv = (texCoord - 0.5) * 2.0;
    //vec3 rd = rayDirfromCam(nCamera.invProjection, nCamera.invView, uv);
    //float blend = clamp(rd.y * 2.0, 0.0, 1.0);

    //vec3 combined = mix(colour * ssao, fogColour, mix(lDepth, 0.0, blend));
    vec3 combined = colour * ssao;
    //vec3 combined = vec3(ssao);

    if (any(lessThan(historyCoords, vec2(0.0))) || any(greaterThan(historyCoords, vec2(1.0)))){
        FragColor.rgb = combined;
        return;
    }
    
    vec3 prevColour = texture(hcolour, historyCoords).rgb;
    vec3 prevColourClamped = colourClamp(1, prevColour);

    FragColor.rgb = mix(combined, prevColourClamped, 0.9);
    //FragColor.rgb = prevColour;
}