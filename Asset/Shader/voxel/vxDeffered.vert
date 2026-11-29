#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;
layout (location = 2) in uint aNormalIndex;
layout (location = 3) in uint aMaterialID;
//layout (location = 3) in int aShadow;
//materialID
out vec3 crntPos;
out vec2 uv;
out vec3 iNormal;
out vec3 tangent;
out vec3 bitangent;
out flat uint materialID;
//out flat int shadow;

out highp vec4 currentPos;
out highp vec4 previousPos;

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

layout(location = 0) uniform vec3 chunkPosition;

vec3 normals[10] = {
    //block 6
    vec3( 0.0f,  1.0f,  0.0f), // up
    vec3( 0.0f, -1.0f,  0.0f), // down
    vec3( 1.0f,  0.0f,  0.0f), // right
    vec3(-1.0f,  0.0f,  0.0f), // left
    vec3( 0.0f,  0.0f,  1.0f), // front
    vec3( 0.0f,  0.0f, -1.0f),  // back
    // cross 4 (10)
    vec3(-0.707107, 0.0,  0.707107),
    vec3(-0.707107, 0.0, -0.707107),
    vec3( 0.707107, 0.0, -0.707107),
    vec3( 0.707107, 0.0,  0.707107)
};

vec3 tangents[10] = {
    //block 6
    vec3( 1.0f, 0.0f,  0.0f), // up
    vec3( 1.0f, 0.0f,  0.0f), // down
    vec3( 0.0f, 0.0f, -1.0f), // right
    vec3( 0.0f, 0.0f,  1.0f), // left
    vec3( 1.0f, 0.0f,  0.0f), // front
    vec3(-1.0f, 0.0f,  0.0f),  // back
    //cross 4 (10)
    vec3( 0.707107, 0.0,  0.707107),
    vec3(-0.707107, 0.0,  0.707107),
    vec3(-0.707107, 0.0, -0.707107),
    vec3( 0.707107, 0.0, -0.707107)
};

vec3 bitangents[10] = {
    //block 6
    vec3(0.0f, 0.0f, -1.0f), // up
    vec3(0.0f, 0.0f,  1.0f), // down
    vec3(0.0f, 1.0f,  0.0f), // right
    vec3(0.0f, 1.0f,  0.0f), // left
    vec3(0.0f, 1.0f,  0.0f), // front
    vec3(0.0f, 1.0f,  0.0f),  // back
    // cross 4 (10)
    vec3(0.0f, 1.0f,  0.0f),
    vec3(0.0f, 1.0f,  0.0f),
    vec3(0.0f, 1.0f,  0.0f),
    vec3(0.0f, 1.0f,  0.0f)
};

uvec3 murmurHash33(uvec3 src) {
    const uint M = 0x5bd1e995u;
    uvec3 h = uvec3(1190494759u, 2147483647u, 3559788179u);
    src *= M; src ^= src>>24u; src *= M;
    h *= M; h ^= src.x; h *= M; h ^= src.y; h *= M; h ^= src.z;
    h ^= h>>13u; h *= M; h ^= h>>15u;
    return h;
}

// 3 outputs, 3 inputs
vec3 hash33(vec3 src) {
    uvec3 h = murmurHash33(floatBitsToUint(src));
    return uintBitsToFloat(h & 0x007fffffu | 0x3f800000u) - 1.0;
}

void main(){

    //generalData
    vec3 posOffset = vec3(0.0f);
    vec3 posOffsetPrv = vec3(0.0f);
    if (aMaterialID == 6){
        vec3 randomness = vec3(1.0) + fract(hash33(aPos + chunkPosition));

        posOffset.x = sin((1.5 + randomness.x) * generalData.time * 1.5) * 0.05 * aUV.y;
        posOffset.y = sin((1.5 + randomness.y) * generalData.time * 0.5) * 0.01 * aUV.y;
        posOffset.z = sin((1.5 + randomness.z) * generalData.time * 0.7) * 0.05 * aUV.y;

        posOffsetPrv.x = sin((1.5 + randomness.x) * generalData.priorTime * 1.5) * 0.05 * aUV.y;
        posOffsetPrv.y = sin((1.5 + randomness.y) * generalData.priorTime * 0.5) * 0.01 * aUV.y;
        posOffsetPrv.z = sin((1.5 + randomness.z) * generalData.priorTime * 0.7) * 0.05 * aUV.y;
    }

    crntPos = vec3(vec4(aPos + chunkPosition + posOffset, 1.0f));
    uv = aUV;

    iNormal   = normals[aNormalIndex];
    tangent   = tangents[aNormalIndex];
    bitangent = bitangents[aNormalIndex];

    materialID = aMaterialID;
    //shadow = aShadow;

    currentPos = nCamera.camMatrix * vec4(crntPos, 1.0f);
    previousPos = nCamera.prevCamMatrix * vec4(vec3(vec4(aPos + chunkPosition + posOffsetPrv, 1.0f)), 1.0f);
    gl_Position = currentPos;
}
