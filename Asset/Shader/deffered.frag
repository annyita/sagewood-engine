#version 460 core

#extension GL_ARB_gpu_shader_int64 : enable
#extension GL_ARB_bindless_texture : require

layout(location = 0) out vec4 gAlbedo;
layout(location = 1) out vec3 gNormal;
layout(location = 2) out vec3 gPosition;
layout(location = 3) out vec3 gSpecular;
layout(location = 4) out vec3 gEmission;
layout(location = 5) out vec4 gVelocity;

//out vec4 FragColor;

in vec3 crntPos;
in vec3 color;
in vec2 texCoord;
in vec4 fragPosLight;

in vec3 iNormal;
in vec3 Tangent;
in vec3 Bitangent;

in highp vec4 currentPos;
in highp vec4 previousPos;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_roughness;
uniform sampler2D texture_normal;
uniform sampler2D texture_emission;
uniform float emissionPowerFactor;

uniform samplerCube skybox;

layout (std140, binding = 0) uniform general {
	float time;
	float priorTime;
	float deltatime; 
	int frame; 
    uint64_t blueNoiseHandle; // uint64_t
    uint64_t bayerMatrixHandle; // uint64_t
} generalData;

layout (std140, binding = 1) uniform camera {
    mat4 camMatrix;
    mat4 prevCamMatrix;
    mat4 invProjection;
    mat4 projection;
    mat4 prevProjection;
    mat4 invPrevProjection;
	mat4 invView;
    mat4 view;
    mat4 prevView;
    mat4 invPrevView;
	vec4 position;
    vec4 orientation;
	vec2 scaledCurrentJitter;
    vec2 scaledPreviousJitter;
} nCamera;

bool animateBinaryAlpha = true;
int totalDrawCount = 0;

//  1 out, 3 in...
float hash13(vec3 p3){
	p3  = fract(p3 * .1031);
    p3 += dot(p3, p3.zyx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

void blueNoiseOpacity(float Threshold){ // for fade out or opacity (cheap) (could fade out near farplane or nearplane)
	sampler2D bluemap =sampler2D(generalData.blueNoiseHandle) ;
	vec2 texSize = vec2(textureSize(bluemap, 0));

	int nFrame = totalDrawCount; // crntPos
	//if (animateBinaryAlpha)  nFrame += generalData.frame;
	vec2 offset = vec2(fract(nFrame * 0.618), fract(nFrame * 0.133));

	vec2 noiseUV = (gl_FragCoord.xy / texSize) + offset;
	
	float noise = texture(bluemap, noiseUV).r;
	
	
	// normal ranges should be 0.0f-1.0f;
	if (noise > Threshold) discard;
}

void main(){
	vec4 albedo = texture(texture_diffuse, texCoord);

	if (albedo.a <= 0.0) discard;
	blueNoiseOpacity(albedo.a);


	vec3 nNormal = normalize(iNormal);
	vec3 nTangent = normalize(Tangent);
	vec3 nBitangent = normalize(Bitangent);

	vec3 normalTex = normalize(texture(texture_normal, texCoord).rgb * 2.0f - 1.0f);
	//vec3 normalTex = normalize(vec3(0.5f, 0.5f, 1.0f) * 2.0f - 1.0f);
	mat3 nTBN = mat3(nTangent, nBitangent, nNormal);

	gAlbedo = albedo;
	gNormal = normalize(nTBN * normalTex);
	//gNormal = normalize(normalTex);
	gPosition = crntPos;
	gSpecular = texture(texture_roughness, texCoord).rgb;
	gEmission = texture(texture_emission, texCoord).rgb * emissionPowerFactor;// * 50.0;

	highp vec2 currentNDC = currentPos.xy / (currentPos.w);
	highp vec2 previousNDC = previousPos.xy / (previousPos.w);
	highp vec2 velocity = (currentNDC + nCamera.scaledCurrentJitter) - (previousNDC + nCamera.scaledPreviousJitter);

	gVelocity = vec4(velocity * 0.5, 1.0, 1.0);// * 900.0; // velocity + alpha
}