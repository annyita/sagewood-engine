#version 460 core

layout(location = 0) uniform sampler2D colour;

out vec4 FragColor;
in vec2 texCoord;

void main(){
    FragColor = texture(colour, texCoord);
}