#version 460 core

out vec4 FragColor;

in vec3 crntPos;
in vec2 uv;
in vec3 iNormal;
in vec3 tangent;
in vec3 bitangent;
in flat uint materialID;
//in flat int shadow;

uniform sampler2DArray vxALB;
uniform sampler2DArray vxNRM;
uniform samplerCube skybox;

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

// gonna use phong blin & lamertion
vec3 directLight(vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal, float roughness){

	float shadow = 0.0f;

	float diffuse = max(dot(normal, direction), 0.0f);
	float diffuseTerm = diffuse * (1.0f - shadow);

	float specular = 0.0f;
	if (diffuse != 0.0f){
	    vec3 reflectionDirection = reflect(-direction, normal);
        vec3 viewDirection = normalize(nCamera.position.xyz - position);
        vec3 halfwayVec = normalize(viewDirection + direction);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

		return ( diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) ) * colour;
	}

	return diffuseTerm * colour;
}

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

	vec3 lightDirection = vec3(1.0f, 0.75f, 0.75f);
	//vec3 lightDirection = vec3(0.0f, 1.0f, 0.0f);
    vec3 direct = directLight(lightDirection, vec3(1.0), 2.0f, crntPos, normal, 0.0); // normal here but iNormal temp
	// should do by sky Colour
    vec3 sky = vec3(0.471f, 0.655f, 1.0f);

	vec3 gi = vec3(mix(0.4, 1.0, direct.r)); // direct + sky  
	//vec3 gi = vec3(direct + sky); // direct + sky   
	/*

	vec3 viewDirection = normalize(nCamera.position.xyz - crntPos);
	vec3 reflectionDirection = reflect(viewDirection, normal);
	vec3 specular = textureLod(skybox, reflectionDirection, 5).rgb  * 0.1;
	//FragColor.rgb = specular;

    FragColor.rgb = albedo * gi + specular;
	//FragColor.rgb = gi + specular;
	*/


    //FragColor.rgb = albedo.rgb * gi;
	FragColor.rgb = albedo.rgb;

	//FragColor.rgb = vec3(uv, 0.0);

    //FragColor.rgb = vec3(shadow);
    //FragColor.rgb = iNormal;
	//FragColor.rgb = vec3(triplanarUVs(crntPos, normal), 0.0); 
}