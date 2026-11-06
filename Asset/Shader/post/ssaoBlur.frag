#version 460 core
layout(location = 0) out float ssaoBlurColour;
layout(location = 0) uniform sampler2D ssaoColour;

in vec2 texCoord;

void main(){

	vec2 texelSize = 1.0 / vec2(textureSize(ssaoColour, 0));
	float result = 0.0;
	for(int x = -2; x < 2; ++x){
		for(int y = -2; y < 2; ++y){
			vec2 offset = vec2(float(x), float(y) * texelSize);
			result += texture(ssaoColour, texCoord + offset).r;
		}
	}

	ssaoBlurColour = result / (4.0 * 4.0);
}