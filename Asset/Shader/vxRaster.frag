#version 460 core

out vec4 FragColor;

in vec3 crntPos;
in vec3 normal;
in flat int materialID;
//in flat int shadow;

uniform sampler2DArray vxALB;

// setup this way incasse you want a top texture
vec4 triplanarMapArray(sampler2DArray fTexture, int index, vec3 position, vec3 normal, vec2 offset = vec2(0.0), vec2 zoom = vec2(1.0)){
	vec2 uvX = position.zy / zoom;
	vec2 uvY = position.xz / zoom;
	vec2 uvZ = position.xy / zoom;

	vec4 tX =texture(fTexture, vec3(uvX + offset, float(index)));
	vec4 tY =texture(fTexture, vec3(uvY + offset, float(index)));
	vec4 tZ =texture(fTexture, vec3(uvZ + offset, float(index)));

	vec3 blendedWeights = abs(normal);
	blendedWeights = pow(blendedWeights, vec3(4.0));
	blendedWeights /= (blendedWeights.x + blendedWeights.y + blendedWeights.z);
	return tX * blendedWeights.x + tY * blendedWeights.y + tZ * blendedWeights.z;
}

vec2 triplanarUVs(vec3 position, vec3 normal, vec2 offset = vec2(0.0), vec2 zoom = vec2(1.0)){
	vec2 uvX = position.zy / zoom;
	vec2 uvY = position.xz / zoom;
	vec2 uvZ = position.xy / zoom;

	vec3 blendedWeights = abs(normal);
	blendedWeights = pow(blendedWeights, vec3(4.0));
	blendedWeights /= (blendedWeights.x + blendedWeights.y + blendedWeights.z);
	return uvX * blendedWeights.x + uvY * blendedWeights.y + uvZ * blendedWeights.z;
}

float linearizeDepth(float depth, float near, float far){
	return (2.0 * near * far) / (far + near - (depth * 2.0 - 1.0) * (far - near));
}

float logisticDepth(float depth, float near, float far, float steepness = 0.5f, float offset = 5.0f){
	float zVal = linearizeDepth(depth, near, far);
	return (1 / (1 + exp(-steepness * (zVal - offset))));
}

void main(){

	vec3 lightDirection = vec3(1.0f, 0.75f, 0.75f);
    float diffuse = max(dot(normal, lightDirection), 0.0f);


    // should do by sky Colour
    vec3 sky = vec3(0.26f, 0.49f, 1.0f);
    vec3 fogColour = vec3(0.85f, 0.85f, 0.90f);

	vec3 gi = vec3(diffuse + sky);

    vec3 albedo = triplanarMapArray(vxALB, materialID, crntPos, normal).rgb;

    vec3 final = (albedo) * gi;

	FragColor.rgb = final;

    // apply fog
    //float depth = logisticDepth(gl_FragCoord.z, 0.1, 500.0, 0.2, 130);
    //vec3 fog = (1.0f - depth) + vec3(depth * fogColour);

    //FragColor.rgb = mix(final, vec3(0.26f, 0.49f, 1.0f), depth) * fog;


    //FragColor.rgb = vec3(shadow);
    //FragColor.rgb = normal;
	//FragColor.rgb = vec3(triplanarUVs(crntPos, normal), 0.0); 
}