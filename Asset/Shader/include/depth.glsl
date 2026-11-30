float linearizeDepth(float depth, float near, float far){
	return (2.0 * near * far) / (far + near - (depth * 2.0 - 1.0) * (far - near));
}

float logisticDepth(float depth, float near, float far, float steepness = 0.5f, float offset = 5.0f){
	float zVal = linearizeDepth(depth, near, far);
	return (1 / (1 + exp(-steepness * (zVal - offset))));
}