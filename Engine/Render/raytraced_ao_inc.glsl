// NVIDIA-RTX Godot closest-hit stage. Only the first diffuse continuation
// uses this factor. Camera-visible emission, direct light, specular paths,
// transparent layers and the DLSS reconstruction guides have their own paths.
float rt_diffuse_accessibility(vec3 position, vec3 normal, uint path_seed, float strength) {
	// Keep the light selector and the BRDF random streams unchanged. The path
	// seed already varies per pixel, frame and path sample.
	uint seed = pcg_hash(path_seed ^ 0xA511E9B3u);
	vec3 direction = lights_local_to_world(sampleHemisphere(rand2(seed)), normal);
	vec3 origin = offset_ray_origin(position, normal);
	const float radius = 0.95;

	// Use the opaque camera lane (includes alpha-tested surfaces). Get the
	// nearest valid triangle, not the first one visited by the BVH.
	rayQueryEXT rq;
	rayQueryInitializeEXT(rq, tlas, RT_RAY_FLAGS, RT_VIS_MASK, origin, 0.002, direction, radius);
	while (rayQueryProceedEXT(rq)) {
		if (rayQueryGetIntersectionTypeEXT(rq, false) != gl_RayQueryCandidateIntersectionTriangleEXT) {
			continue;
		}
		uint geometry_idx = RT_RQ_GEOMETRY_IDX(rq, false);
		uint flags = rt_entry_material_flags(geometry_idx);
		if ((flags & RT_MAT_FLAG_ALPHA_SCISSOR) != 0u) {
			// A custom cutout without a readable opacity texture must not
			// leave a rectangular shadow around a leaf.
			if ((flags & RT_MAT_FLAG_NO_RAY_QUERY_ALPHA) != 0u ||
					!ray_query_alpha_test(geometry_idx, rayQueryGetIntersectionPrimitiveIndexEXT(rq, false),
							rayQueryGetIntersectionBarycentricsEXT(rq, false))) {
				continue;
			}
		}
		rayQueryConfirmIntersectionEXT(rq);
	}
	if (rayQueryGetIntersectionTypeEXT(rq, true) == gl_RayQueryCommittedIntersectionNoneEXT) {
		return 1.0;
	}
	float distance_to_hit = rayQueryGetIntersectionTEXT(rq, true);
	return 1.0 - strength * (1.0 - smoothstep(0.025, radius, distance_to_hit));
}

