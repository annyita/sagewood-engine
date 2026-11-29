#version 460 core
layout(location = 0) out float ssaoColour;

layout(location = 0) uniform sampler2D depthTexture;
layout(location = 1) uniform sampler2D noiseTexture;
layout(location = 2) uniform float noiseScale;

in vec2 texCoord;

layout (std140, binding = 0) uniform general {
	float time;
	float priorTime;
	float deltatime; 
	int frame; 
    uvec2 blueNoiseHandle; // uint64_t
    uvec2 bayerMatrixHandle; // uint64_t
} generalData;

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

uniform vec3 samples[64];

// parameters
int kernelSize = 64;
//float radius = 3.5; // def 0.5
//float radius = 1.0; // def 0.5
float radius = 0.5;
float bias = 0.025;
float power = 2.0;

vec3 viewPosFromDepth(float depth, mat4 invProjMatrix, vec2 uv) {
    float z = depth * 2.0 - 1.0;

    vec4 clipSpacePosition = vec4(uv * 2.0 - 1.0, z, 1.0);
    vec4 viewSpacePosition = invProjMatrix * clipSpacePosition;

    // Perspective division
    viewSpacePosition /= viewSpacePosition.w;

    return viewSpacePosition.xyz;
}

// thanks dustmite
vec3 getViewPos(vec2 uv, mat4 invProj){
    float depth = texture(depthTexture, uv).r;
    vec4 ndc = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 vp = invProj * ndc;
    return vp.xyz / vp.w;
}

vec3 reconstructViewNormal(vec2 uv, vec3 vp, mat4 invProj){
    vec2 texelSize = 1.0 / textureSize(depthTexture, 0);
    vec3 viewTop = getViewPos(uv + vec2(0.0, texelSize.y), invProj);
    vec3 viewRight = getViewPos(uv + vec2(texelSize.x, 0.0), invProj);
    
    vec3 dx = viewRight - vp;
    vec3 dy = viewTop - vp;
    
    return normalize(cross(dx, dy));
}

vec3 reconstructWorldNormal(vec2 uv, vec3 vp, mat4 invProj, mat4 invView){
    return normalize(mat3(invView) * reconstructViewNormal(uv, getViewPos(uv, invProj), invProj) );
}

void main(){
    // inputs
    float depth = texture(depthTexture , texCoord).r;

    if (depth >= 1.0){
        ssaoColour = 1.0f;
        return;
    }

    vec3 position = viewPosFromDepth(depth, nCamera.invProjection, texCoord);
    vec3 normal = reconstructViewNormal(texCoord, getViewPos(texCoord, nCamera.invProjection), nCamera.invProjection);
    vec3 randomVector = normalize(texture(noiseTexture, texCoord * noiseScale).rgb);

    // TBN
    vec3 tangent = normalize(randomVector - normal * dot(randomVector, normal));
    vec3 bitangent = cross(normal, tangent);
    mat3 TBN = mat3(tangent, bitangent, normal);

    //
    float occlusion = 0.0;
    for (int i = 0; i < kernelSize; ++i){
    
        // get sample position
        vec3 samplePos = TBN * samples[i];
        samplePos = position + samplePos * radius;

        vec4 offset = vec4(samplePos, 1.0);
        offset = nCamera.projection * offset; // inverse expensive, please replace in a bit // view to clipspace 
        offset.xyz /= offset.w; // perspective divide
        offset.xyz = offset.xyz * 0.5 + 0.5; // transform into an NDC?
    
        float nsampleDepth = texture(depthTexture, offset.xy).r;
        float sampleDepth = viewPosFromDepth(nsampleDepth, nCamera.invProjection, offset.xy).z;

        float rangeCheck = smoothstep(0.0, 1.0, radius / abs(position.z - sampleDepth));
        occlusion += (sampleDepth >= samplePos.z + bias ? 1.0 : 0.0) * rangeCheck;
    }

    occlusion = 1.0 - (occlusion / kernelSize);

    ssaoColour = pow(occlusion, power);
}