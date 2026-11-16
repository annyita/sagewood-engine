#version 460 core

out vec4 FragColor;

in vec3 crntPos;
in vec2 uv;
in vec3 iNormal;
in vec3 tangent;
in vec3 bitangent;

void main(){

	FragColor.rgb = crntPos;

}