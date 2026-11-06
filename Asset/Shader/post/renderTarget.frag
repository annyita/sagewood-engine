#version 460 core

layout(location = 0) uniform sampler2D renderTargetTexture;
layout(location = 1) uniform sampler2D depthTexture;
layout(location = 2) uniform sampler2D ssaoColour;

out vec4 FragColor;

in vec2 texCoord;

layout (std140, binding = 0) uniform camera {
    mat4 camMatrix;
    mat4 invProjection;
	mat4 invView;
	vec4 position;
} nCamera;


vec3 ACESFilm(vec3 x) {
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return clamp((x*(a*x+b))/(x*(c*x+d)+e), 0.0, 1.0);
}

float linearizeDepth(float depth, float near, float far){
	return (2.0 * near * far) / (far + near - (depth * 2.0 - 1.0) * (far - near));
}

vec3 WorldPosFromDepth(float depth, mat4 invProjMatrix, mat4 invViewMat) {
    float z = depth * 2.0 - 1.0;

    vec4 clipSpacePosition = vec4(texCoord * 2.0 - 1.0, z, 1.0);
    vec4 viewSpacePosition = invProjMatrix * clipSpacePosition;

    // Perspective division
    viewSpacePosition /= viewSpacePosition.w;

    vec4 worldSpacePosition = invViewMat * viewSpacePosition;

    return worldSpacePosition.xyz;
}

// thanks dustmite
vec3 getViewPos(vec2 uv, mat4 invProj){
    float depth = texture(depthTexture, uv).r;
    vec4 ndc = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 vp = invProj * ndc;
    return vp.xyz / vp.w;
}

vec3 reconstructViewNormal(vec2 uv, vec3 vp, mat4 invProj){
    vec2 texelSize = 1.0 / textureSize(depthTexture, 0);
    vec3 viewTop = getViewPos(uv + vec2(0.0, texelSize.y), invProj);
    vec3 viewRight = getViewPos(uv + vec2(texelSize.x, 0.0), invProj);
    
    vec3 dx = viewRight - vp;
    vec3 dy = viewTop - vp;
    
    return normalize(cross(dx, dy));
}

vec3 reconstructWorldNormal(vec2 uv, vec3 vp, mat4 invProj, mat4 invView){
    return normalize(mat3(invView) * reconstructViewNormal(uv, getViewPos(uv, invProj), invProj) );
}

void main(){
    //float depth = texture(depthTexture , texCoord).r;
    //vec3 wp = WorldPosFromDepth(depth, nCamera.invProjection, nCamera.invView);
    //vec3 wn = reconstructWorldNormal(texCoord, getViewPos(texCoord, nCamera.invProjection), nCamera.invProjection, nCamera.invView);
    float ssao = texture(ssaoColour, texCoord).r;

    vec3 colour = texture(renderTargetTexture , texCoord).rgb;

    float dramaticSSAO = pow(ssao, 1.0 / 0.5);

    //FragColor.rgb = vec3(dramaticSSAO);
    //FragColor.rgb = wn;
    //FragColor.rgb = vec3(linearizeDepth(texture(depthTexture , texCoord).r, 0.001, 500.0));
    FragColor.rgb = ACESFilm((colour * ssao) * 0.5);
	//FragColor.rgb = pow(ACESFilm(texture(renderTargetTexture , texCoord).rgb * 1.0), vec3(1.0 / 2.2));
}