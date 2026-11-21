#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTex;

out vec2 texCoord;

out highp vec4 currentPos;
out highp vec4 previousPos;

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

void main(){
    texCoord = aTex;
    
    currentPos  = nCamera.camMatrix * vec4(aPos, 1.0f);
    previousPos = nCamera.prevCamMatrix * vec4(aPos, 1.0f);

    gl_Position = vec4(aPos, 1.0f);
}
