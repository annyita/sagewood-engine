#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;
layout (location = 2) in uint aNormalIndex;

out vec3 crntPos;
out vec2 uv;
out vec3 iNormal;
out vec3 tangent;
out vec3 bitangent;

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

// ordered for specfically this
vec3 normals[6] = {
    //block 6
    vec3( 0.0f,  0.0f,  1.0f), // front
    vec3( 0.0f,  0.0f, -1.0f), // back
    vec3(-1.0f,  0.0f,  0.0f), // left
    vec3( 1.0f,  0.0f,  0.0f), // right
    vec3( 0.0f, -1.0f,  0.0f), // down
    vec3( 0.0f,  1.0f,  0.0f)  // up
};

vec3 tangents[6] = {
    //block 6
    vec3( 1.0f, 0.0f,  0.0f), // front
    vec3(-1.0f, 0.0f,  0.0f), // back
    vec3( 0.0f, 0.0f,  1.0f), // left
    vec3( 0.0f, 0.0f, -1.0f), // right
    vec3( 1.0f, 0.0f,  0.0f), // down
    vec3( 1.0f, 0.0f,  0.0f)  // up
};

vec3 bitangents[6] = {
    //block 6
    vec3(0.0f, 1.0f,  0.0f), // front
    vec3(0.0f, 1.0f,  0.0f), // back
    vec3(0.0f, 1.0f,  0.0f), // left
    vec3(0.0f, 1.0f,  0.0f), // right
    vec3(0.0f, 0.0f,  1.0f), // down
    vec3(0.0f, 0.0f, -1.0f)  // up

};

uniform mat4 transformation;

void main(){
    crntPos = vec3(transformation * vec4(aPos, 1.0f));
    uv = aUV;

    iNormal   = normals[aNormalIndex];
    tangent   = tangents[aNormalIndex];
    bitangent = bitangents[aNormalIndex];

    gl_Position = nCamera.camMatrix * vec4(crntPos, 1.0f);
}