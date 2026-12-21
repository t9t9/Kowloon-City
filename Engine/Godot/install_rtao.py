"""Install short-range diffuse occlusion on NVIDIA-RTX Godot 49a825dc.

The shader is shared across projects. The renderer setting defaults to zero.
Keep the generated engine checkout incremental and fail on mismatched sources.
"""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
SHADER = ROOT / 'Render' / 'raytraced_ao_inc.glsl'


def install(engine):
    renderer = engine / 'servers/rendering'
    native = renderer / 'renderer_rd/forward_clustered'
    shaders = renderer / 'renderer_rd/shaders/raytracing'
    files = {}

    def insert(path, anchor, addition):
        text = files.get(path, path.read_text(encoding='utf8'))
        if text.count(anchor) != 1:
            raise RuntimeError(f'Unexpected RTX source in {path}: {anchor}')
        updated = anchor + addition
        if updated not in text:
            files[path] = text.replace(anchor, updated)

    # Slot 23 is the last free float of the existing 24-float UBO.
    header = native / 'scene_shader_raytracing.h'
    if 'RT_PARAM_COUNT = 24;' not in header.read_text(encoding='utf8'):
        raise RuntimeError('Unexpected ray tracing parameter layout')
    insert(renderer / 'rendering_server.cpp',
           '\tGLOBAL_DEF(PropertyInfo(Variant::INT, "rendering/pathtracing/decals", PROPERTY_HINT_ENUM, "All Hits,Skip After Diffuse,Singular Only"), 0);\n',
           '\tGLOBAL_DEF(PropertyInfo(Variant::FLOAT, "rendering/pathtracing/rtao_strength", PROPERTY_HINT_RANGE, "0,1,0.01"), 0.0);\n')
    insert(header,
           '\tstatic constexpr int RT_PARAM_VOLUMETRIC_FOG_SAMPLING = 22; // RSE::EnvironmentVolumetricFogSampling.\n',
           '\tstatic constexpr int RT_PARAM_RTAO_STRENGTH = 23;\n')
    insert(native / 'render_raytracing.cpp',
           '\t\trt_ubo.params[SceneShaderRaytracing::RT_PARAM_DECAL_MODE] = float(GLOBAL_GET_CACHED(int, "rendering/pathtracing/decals"));\n',
           '\t\trt_ubo.params[SceneShaderRaytracing::RT_PARAM_RTAO_STRENGTH] = CLAMP(float(GLOBAL_GET_CACHED(double, "rendering/pathtracing/rtao_strength")), 0.0f, 1.0f);\n')
    insert(shaders / 'raytracing_inc.glsl',
           '#define RT_PARAM_VOLUMETRIC_FOG_SAMPLING 22 // rt_params[5].z - VOLUMETRIC_FOG_SAMPLING_* froxel lookup filter\n',
           '#define RT_PARAM_RTAO_STRENGTH 23 // rt_params[5].w\n')
    closest = shaders / 'raytracing_closest_hit_common_inc.glsl'
    insert(closest, '// HIT DATA\n// ============================================================================\n',
           '\n#include "raytraced_ao_inc.glsl"\n')
    insert(closest, '\tps.throughput *= brdf_weight;\n',
           '\tfloat ao_strength = get_rt_param(RT_PARAM_RTAO_STRENGTH);\n'
           '\tif (ao_strength > 0.0 && total_bounces == 0u && brdf_type == DIFFUSE_TYPE && (ps.packed_bounces_flags & PEEL_RAY_FLAG) == 0u) {\n'
           '\t\tps.throughput *= rt_diffuse_accessibility(h.hit_pos, h.geometry_normal, ps.rng_state, ao_strength);\n'
           '\t}\n')
    files[shaders / SHADER.name] = SHADER.read_text(encoding='utf8')
    for path, text in files.items():
        if not path.is_file() or path.read_text(encoding='utf8') != text:
            path.write_bytes(text.encode('utf8'))
            print('RTAO:', path.name)


if __name__ == '__main__':
    install(Path(sys.argv[1]).resolve())

