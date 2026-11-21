#version 460 core

layout(location = 0) out vec4 gAlbedo;
layout(location = 1) out vec3 gNormal;
layout(location = 2) out vec3 gPosition;
layout(location = 3) out vec3 gSpecular;
layout(location = 4) out vec3 gEmission;
layout(location = 5) out vec4 gVelocity;

in vec3 crntPos;
in vec2 uv;
in vec3 iNormal;
in vec3 tangent;
in vec3 bitangent;
in flat uint materialID;
//in flat int shadow;

in highp vec4 currentPos;
in highp vec4 previousPos;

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

uniform sampler2DArray vxALB;
uniform sampler2DArray vxNRM;
uniform samplerCube skybox;

void main(){
	vec3 uvw = vec3(uv, float(materialID));

	mat3 nTBN = mat3(normalize(tangent), normalize(bitangent), normalize(iNormal));
	vec3 normal = normalize(nTBN * normalize(texture(vxNRM, uvw).rgb * 2.0f - 1.0f));

    vec4 albedo = texture(vxALB, uvw);
	/**/
	vec3 biometint = vec3(0.4745, 0.7529, 0.3529)  * 0.7;
	// grass side
	if (materialID == 2 && albedo.a < 1.0){ // tint
		albedo.rgb *= biometint;
	}
	else{

	if (albedo.a < 1.0) discard; 

		switch (materialID){
			case 3:
			albedo.rgb *= biometint;
			break;
			case 6:
			albedo.rgb *= biometint; // * 1.5
			break;
		}
	
		
	}

	gAlbedo = albedo;
	gNormal   = normal;
	gPosition = crntPos;
	gSpecular = vec3(0.0, 1.0, 0.0);

    highp vec2 currentNDC = currentPos.xy / (currentPos.w);
	highp vec2 previousNDC = previousPos.xy / (previousPos.w);
	highp vec2 velocity = (currentNDC + nCamera.scaledCurrentJitter) - (previousNDC + nCamera.scaledPreviousJitter);

	gVelocity = vec4(velocity * 0.5, 1.0, 1.0);// * 900.0; // velocity + alpha
}