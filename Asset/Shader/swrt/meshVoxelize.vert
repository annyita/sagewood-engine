#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
//layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex; // UV
layout (location = 4) in vec3 aTangent;
layout (location = 5) in vec3 aBitangent;

out DATA{
    vec3 crntPos;
    vec3 normal;
    vec3 tangent;
    vec3 bitangent;
    vec2 texCoord;
} data_out;

uniform mat4 model; // Final model matrix combining all transformations
uniform mat3 normalMatrix;

void main(){
    data_out.crntPos = vec3(model * vec4(aPos, 1.0f));
    data_out.texCoord = aTex;

    data_out.normal = normalMatrix * aNormal;
    data_out.tangent = normalMatrix * aTangent;
    data_out.bitangent = normalMatrix * aBitangent;
    //gl_Position = camMatrix * vec4(crntPos, 1.0f);
}