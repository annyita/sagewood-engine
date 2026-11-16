#version 460 core

layout(location = 0) uniform sampler2D target;

out vec4 FragColor;

in vec2 texCoord;

void main(){
	FragColor.rgb = texture(target, texCoord).rgb;
}