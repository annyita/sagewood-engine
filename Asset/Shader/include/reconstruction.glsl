vec3 viewPosFromDepth(float depth, mat4 invProjMatrix, vec2 uv) {
    float z = depth * 2.0 - 1.0;

    vec4 clipSpacePosition = vec4(uv * 2.0 - 1.0, z, 1.0);
    vec4 viewSpacePosition = invProjMatrix * clipSpacePosition;

    // Perspective division
    viewSpacePosition /= viewSpacePosition.w;

    return viewSpacePosition.xyz;
}

// thanks dustmite
vec3 getViewPos(vec2 uv, mat4 invProj, sampler2D iDepth){
    float depth = texture(iDepth, uv).r;
    vec4 ndc = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 vp = invProj * ndc;
    return vp.xyz / vp.w;
}

vec3 reconstructViewNormal(vec2 uv, vec3 vp, mat4 invProj, sampler2D iDepth){
    vec2 texelSize = 1.0 / textureSize(iDepth, 0);
    vec3 viewTop = getViewPos(uv + vec2(0.0, texelSize.y), invProj, iDepth);
    vec3 viewRight = getViewPos(uv + vec2(texelSize.x, 0.0), invProj, iDepth);
    
    vec3 dx = viewRight - vp;
    vec3 dy = viewTop - vp;
    
    return normalize(cross(dx, dy));
}

vec3 reconstructWorldNormal(vec2 uv, vec3 vp, mat4 invProj, mat4 invView, sampler2D iDepth){
    return normalize(mat3(invView) * reconstructViewNormal(uv, getViewPos(uv, invProj, iDepth), invProj, iDepth) );
}
