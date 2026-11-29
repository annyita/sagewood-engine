#version 460 core

//layout(location = 0) out vec4 gAlbedo;
//layout(location = 1) out vec3 gNormal;
//layout(location = 2) out vec3 gPosition;
//layout(location = 3) out vec3 gSpecular;
layout(location = 4) out vec3 gEmission;
layout(location = 5) out vec4 gVelocity;

in highp vec4 currentPos;
in highp vec4 previousPos;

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

void main(){

	highp vec2 currentNDC = currentPos.xy / (currentPos.w);
	highp vec2 previousNDC = previousPos.xy / (previousPos.w);
	highp vec2 velocity = (currentNDC + nCamera.scaledCurrentJitter) - (previousNDC + nCamera.scaledPreviousJitter);

	gVelocity = vec4(velocity * 0.5, 1.0, 1.0);// * 900.0; // velocity + alpha
    gEmission = vec3(0.0f);
}