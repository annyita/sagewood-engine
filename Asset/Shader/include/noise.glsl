void blueNoiseOpacity(float Threshold, int iframe, sampler2D bluenoiseSampler){ // for fade out or opacity (cheap) (could fade out near farplane or nearplane)
	vec2 texSize = vec2(textureSize(bluenoiseSampler, 0));

	int nFrame = iframe; // crntPos
	//if (animateBinaryAlpha)  nFrame += generalData.frame;
	vec2 offset = vec2(fract(nFrame * 0.618), fract(nFrame * 0.133));

	vec2 noiseUV = (gl_FragCoord.xy / texSize) + offset;
	
	float noise = texture(bluenoiseSampler, noiseUV).r;
	
	// normal ranges should be 0.0f-1.0f;
	if (noise > Threshold) discard;
}