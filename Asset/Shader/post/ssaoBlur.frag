#version 460 core
layout(location = 0) out float ssaoBlurColour;
layout(location = 0) uniform sampler2D ssaoColour;

in vec2 texCoord;

int radius = 2;
float radius2 = 2 * 2;

void main(){

	vec2 texelSize = 1.0 / vec2(textureSize(ssaoColour, 0));
	float result = 0.0;
	for(int x = -radius; x < radius; ++x){
		for(int y = -radius; y < radius; ++y){
			vec2 offset = vec2(float(x), float(y) * texelSize);
			result += texture(ssaoColour, texCoord + offset).r;
		}
	}

	ssaoBlurColour = result / (radius2 * radius2);
}