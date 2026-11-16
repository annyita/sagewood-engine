#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex; // UV
layout (location = 4) in vec3 aTangent;
layout (location = 5) in vec3 aBitangent;

out vec3 crntPos;
out vec3 color;
out vec2 texCoord;
out vec4 fragPosLight;

out vec3 iNormal;
out vec3 Tangent;
out vec3 Bitangent;

layout (std140, binding = 1) uniform camera {
    mat4 camMatrix;
    mat4 invProjection;
    mat4 Projection;
	mat4 invView;
    mat4 view;
	vec4 position;
    vec4 orientation;
} nCamera;

//uniform mat4 camMatrix;
uniform mat4 model; // Final model matrix combining all transformations
uniform mat3 normalMatrix;

void main(){
    crntPos = vec3(model * vec4(aPos, 1.0f));

    iNormal = normalMatrix * aNormal;
    Tangent = normalMatrix * aTangent;
    Bitangent = normalMatrix * aBitangent;

    //vec3 Norm = normalize(normalMatrix * aNormal);
    //Normal = Norm;
    color = aColor;
    texCoord = aTex;

    gl_Position = nCamera.camMatrix * vec4(crntPos, 1.0f);
}
