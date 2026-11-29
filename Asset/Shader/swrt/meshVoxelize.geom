#version 460 core

layout (triangles) in;
layout (triangle_strip, max_vertices = 3) out;

out vec3 crntPos;
out vec3 iNormal;
out vec3 tangent;
out vec3 bitangent;
out vec2 texCoord;

in DATA{
    vec3 crntPos;
    vec3 normal;
    vec3 tangent;
    vec3 bitangent;
    vec2 texCoord;
} data_in[];

uniform mat4 orthoMatrixX;
uniform mat4 orthoMatrixY;
uniform mat4 orthoMatrixZ;

vec3 faceNormalFromTriangle(vec3 a, vec3 b, vec3 c){
    return cross(b - a, c - a);
}

void main(){

    vec3 faceNormal = faceNormalFromTriangle(data_in[0].crntPos, data_in[1].crntPos, data_in[2].crntPos);
    float maxAxis = max(faceNormal.x, max(faceNormal.y, faceNormal.z));

    mat4 ortho = mat4(1.0);
    if (maxAxis == faceNormal.x)      { ortho = orthoMatrixX;} // x
    else if (maxAxis == faceNormal.y) { ortho = orthoMatrixY;} // y
    else                              { ortho = orthoMatrixZ;} // z / default

    for (int i = 0; i < 3; i++){

        gl_Position = ortho * vec4(data_in[i].crntPos, 1.0);
        texCoord = data_in[i].texCoord;
        crntPos = data_in[i].crntPos;

        iNormal    = data_in[i].normal;
        tangent    = data_in[i].tangent;
        bitangent  = data_in[i].bitangent;

        EmitVertex();
    }


    EndPrimitive();
}