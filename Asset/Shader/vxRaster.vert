#version 460 core

layout (location = 0) in vec3 aPos;
//layout (location = 1) in vec4 aColour;
layout (location = 1) in int aNormalIndex;
layout (location = 2) in int aMaterialID;
layout (location = 3) in int aShadow;
//materialID
out vec3 crntPos;
out vec3 normal;
out flat int materialID;
//out flat int shadow;

layout (std140, binding = 0) uniform camera {
    mat4 camMatrix;
    mat4 invProjection;
	mat4 invView;
	vec4 position;
} nCamera;

layout(location = 0) uniform vec3 chunkPosition;

vec3 normals[6] = {
    vec3( 0.0f,  1.0f,  0.0f), // up
    vec3( 0.0f, -1.0f,  0.0f), // down
    vec3( 1.0f,  0.0f,  0.0f), // right
    vec3(-1.0f,  0.0f,  0.0f), // left
    vec3( 0.0f,  0.0f,  1.0f), // front
    vec3( 0.0f,  0.0f, -1.0f)  // back
};

void main(){
    crntPos = vec3(vec4(aPos + chunkPosition, 1.0f));

    normal = normals[aNormalIndex];
    materialID = aMaterialID;
    //shadow = aShadow;

    gl_Position = nCamera.camMatrix * vec4(crntPos, 1.0f);
}
