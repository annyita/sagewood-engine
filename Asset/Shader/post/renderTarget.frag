#version 460 core

layout(location = 0) uniform sampler2D renderTargetTexture;

out vec4 FragColor;

in vec2 texCoord;

void main(){

	FragColor = vec4(texture(renderTargetTexture , texCoord).rgb, 1.0);
}