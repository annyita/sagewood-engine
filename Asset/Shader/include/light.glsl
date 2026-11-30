struct light {
	vec4 colourintensity; // 16 (colour + intensity)
	vec4 positionRadius; // 32
	vec4 direction; // 48
	float attenuation; // 52
	float pad; // 56
	float pad2; // 60
	int type; // 64
};

layout(std430, binding = 0) buffer lightBuffer {
    light lights[];
};

// gonna use phong blin & lamertion
vec3 directLight(vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal, float roughness, vec3 cameraPosition){
	float shadow = 0.0f;

	float diffuse = max(dot(normal, direction), 0.0f);
	float diffuseTerm = diffuse * (1.0f - shadow);

	float specular = 0.0f;
	if (diffuse != 0.0f){
	    //vec3 reflectionDirection = reflect(-direction, normal);
        vec3 viewDirection = normalize(cameraPosition - position);
        vec3 halfwayVec = normalize(viewDirection + direction);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

		return ( diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) ) * colour;
	}

	return diffuseTerm * colour;
}

vec3 spotLight(vec3 lightPosition, vec3 direction, vec3 colour, float specularPower, vec3 position, vec3 normal, float roughness, vec3 cameraPosition){
    // controls how big the area that is lit up is
    float outerCone = 0.90f;
    float innerCone = 0.95f;

    // ambient lighting
    //float ambient = 0.0f;

    float shadow = 0.0;

    vec3 lightDirection = normalize(lightPosition - position);
    float diffuse = max(dot(normal, lightDirection), 0.0f);

    // calculates the intensity of the crntPos based on its angle to the center of the light cone
    float angle = dot(direction, -lightDirection); // direction
    float inten = clamp( (angle - outerCone) / (innerCone - outerCone), 0.0f, 1.0);

    float diffuseTerm = (diffuse * (1.0f - shadow) * inten + 0.0f);

    float specular = 0.0f;
    if (diffuse != 0.0f){
        vec3 viewDirection = normalize(cameraPosition - position);
        //vec3 reflectionDirection = reflect(-lightDirection, normal);

        vec3 halfwayVec = normalize(lightDirection + viewDirection);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

        return (diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) * inten) * colour;
    }

    return diffuseTerm * colour;
}


vec3 pointLight(vec3 lightPosition, vec3 colour, float specularPower, float radius, vec3 position, vec3 normal, float roughness, vec3 cameraPosition){
    float shadow = 0.0;

    vec3 lightVec = lightPosition - position;

    // intensity of light with respect to distance
    float dist = length(lightVec);
    float a = 3.00f;
    float b = 0.70f;
    float inten = 1.0f / (a * dist * dist + b * dist + 1.0) * radius;

    // ambient lighting
    //float ambient = 0.0f;

    vec3 lightDirection = normalize(lightVec);
    float diffuse = max(dot(normal, lightDirection), 0.0f);
    float diffuseTerm = (diffuse * (1.0f - shadow) * inten + 0.0f);

    float specular = 0.0f;
    if (diffuse != 0.0f){
        // specular lighting
        //float specularLight = 0.50f;
        vec3 viewDirection = normalize( cameraPosition - position);
        //vec3 reflectionDirection = reflect(-lightDirection, normal);

        vec3 halfwayVec = normalize(lightDirection + viewDirection);

        float specAmount = pow(max(dot(normal, halfwayVec), 0.0f), 16);
        specular = specAmount * specularPower;

    return (diffuseTerm + (1.0 - roughness) * specular * (1.0f - shadow) * inten) * colour;
    }
    return diffuseTerm * colour;
}

vec3 lightDirect(vec3 position, vec3 normal, float roughness, vec3 cameraPosition){
    vec3 colour = vec3(0.0);

    for (int i = 0; i < lights.length(); i++){

        light cLight = lights[i];

        switch(cLight.type){
        case 0: // TYPE_POINT
            colour += pointLight(cLight.positionRadius.xyz, cLight.colourintensity.xyz, 1.0, cLight.positionRadius.w, position, normal, roughness, cameraPosition);
        break;
        case 1: // TYPE_SPOTLIGHT
             colour += spotLight(cLight.positionRadius.xyz, cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal, roughness, cameraPosition);
        break;
        case 2: // TYPE_DIRECTIONAL
            colour += directLight(cLight.direction.xyz, cLight.colourintensity.xyz, 1.0, position, normal, roughness, cameraPosition);
        break;
        }
    }

    return colour;
}