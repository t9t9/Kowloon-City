extends Node3D

var env := Environment.new()
var sun := DirectionalLight3D.new()
var surface := ShaderMaterial.new()
var glazing := ShaderMaterial.new()
var branches:=ShaderMaterial.new()
var cloth:=ShaderMaterial.new()
var sky_material:=ShaderMaterial.new()
var ambient_occlusion:=not OS.get_cmdline_user_args().has("--no-ao")
const RTAO_SETTING := "rendering/pathtracing/rtao_strength"
const RTAO_STRENGTH := .22
var rtao_enabled := false
var daylight := false
var afternoon := false
var raining := true
var path_traced := false
var dlss := false
var has_rt := false
var can_dlss := false
var balanced := false
var ultra := false
var active_pipeline:=false
var lamps: Array[OmniLight3D] = []
const MAPS := {
    "ph_damp_color":"pbr/damp_color.jpg",
    "ph_damp_normal":"pbr/damp_normal.jpg",
    "ph_damp_arm":"pbr/damp_arm.jpg",
    "ph_render_color":"pbr/render_color.jpg",
    "ph_render_normal":"pbr/render_normal.jpg",
    "ph_render_arm":"pbr/render_arm.jpg",
    "ph_ceramic_color":"pbr/ceramic_color.jpg",
    "ph_ceramic_normal":"pbr/ceramic_normal.jpg",
    "ph_ceramic_arm":"pbr/ceramic_arm.jpg",
    "ph_oxide_color":"pbr/oxide_color.jpg",
    "ph_oxide_normal":"pbr/oxide_normal.jpg",
    "ph_oxide_arm":"pbr/oxide_arm.jpg",
    "ph_iron_color":"pbr/iron_color.jpg",
    "ph_iron_normal":"pbr/iron_normal.jpg",
    "ph_iron_arm":"pbr/iron_arm.jpg",
    "ph_wood_color":"pbr/wood_color.jpg",
    "ph_wood_normal":"pbr/wood_normal.jpg",
    "ph_wood_arm":"pbr/wood_arm.jpg",

    "turf":"aerial_grass_rock_diff_2k.jpg", "turf_n":"aerial_grass_rock_nor_gl_2k.jpg", "turf_arm":"aerial_grass_rock_arm_2k.jpg",
    "stone":"rock_face_03_diff_2k.jpg", "stone_n":"rock_face_03_nor_gl_2k.jpg", "stone_arm":"rock_face_03_arm_2k.jpg",
    "clay":"dry_ground_01_diff_2k.jpg", "clay_n":"dry_ground_01_nor_gl_2k.jpg", "clay_arm":"dry_ground_01_arm_2k.jpg",
    "plaster":"patina.png", "concrete":"concrete_Diffuse.jpg",
    "concrete_arm":"concrete_arm.jpg", "concrete_n":"concrete_nor_gl.jpg",
    "asphalt":"worn_asphalt-Diffuse.jpg", "asphalt_n":"worn_asphalt-nor_gl.jpg",
    "asphalt_arm":"worn_asphalt-arm.jpg", "zinc":"rusty_metal_Diffuse.jpg",
    "zinc_n":"rusty_metal_nor_gl.jpg", "zinc_arm":"rusty_metal_arm.jpg",
    "stalls":"shops.png", "paper":"posters.png",
    "neon":"neon.png", "boards":"boards.png",
    "tenements":"tonglau.png", "inscriptions":"inscriptions.png"
}

func setup(data: Dictionary, headless: bool):
    if headless: return
    var rd := RenderingServer.get_rendering_device()
    var sl := Engine.get_singleton("Streamline") if Engine.has_singleton("Streamline") else null
    can_dlss = sl != null and sl.call("get_capability",0) and ClassDB.class_has_integer_constant("Viewport","SCALING_3D_MODE_DLSS")
    has_rt = can_dlss and sl.call("get_capability",2) and rd != null and rd.has_feature(RenderingDevice.SUPPORTS_RAYTRACING_PIPELINE) and "pathtracing_enabled" in env
    print("GPU ",RenderingServer.get_video_adapter_name()," | DLSS SR ",can_dlss," | Vulkan RT + DLSS RR ",has_rt)
    cloth.shader=preload("res://cloth.gdshader")
    cloth.set_shader_parameter("plaster",preload("res://assets/patina.png"))
    branches.shader=preload("res://sprays.gdshader")
    branches.set_shader_parameter("sprays",load("res://assets/sprays.png"))
    surface.shader = preload("res://city.gdshader")
    for key in MAPS:
        surface.set_shader_parameter(key,load("res://assets/"+MAPS[key]))
    glazing.shader=preload("res://interior.gdshader")
    glazing.set_shader_parameter("probes",preload("res://assets/room_probes.png"))
    glazing.set_shader_parameter("shop_probes",preload("res://assets/shop_probes.png"))
    glazing.set_shader_parameter("windows",preload("res://assets/windows.png"))
    for key in ["plaster","concrete","concrete_n"]:
        glazing.set_shader_parameter(key,surface.get_shader_parameter(key))
    var world := WorldEnvironment.new()
    world.environment=env
    add_child(world)
    var sky := Sky.new()
    sky_material.shader=preload("res://clear_sky.gdshader")
    sky.sky_material=sky_material
    env.sky=sky
    env.background_mode=Environment.BG_SKY
    env.ambient_light_source=Environment.AMBIENT_SOURCE_COLOR
    env.reflected_light_source=Environment.REFLECTION_SOURCE_SKY
    env.ambient_light_sky_contribution=0.15
    env.tonemap_mode=Environment.TONE_MAPPER_ACES
    env.tonemap_white=6.4
    env.glow_enabled=true
    env.glow_intensity=.626
    env.glow_strength=1.085
    env.glow_bloom=.049
    env.glow_hdr_threshold=1.04
    env.glow_blend_mode=Environment.GLOW_BLEND_MODE_ADDITIVE
    env.fog_enabled=true
    env.fog_density=.0031
    env.fog_sky_affect=.23
    env.volumetric_fog_density=.007
    env.volumetric_fog_length=48
    env.volumetric_fog_albedo=Color(.71,.76,.86)
    env.volumetric_fog_ambient_inject=.16
    env.volumetric_fog_sky_affect=.12
    env.volumetric_fog_detail_spread=2.0
    env.ssao_horizon=.064
    env.ssao_sharpness=.91
    env.ssao_power=1.74
    env.ssao_detail=1.42
    env.ssao_light_affect=.31
    env.ssil_radius=3.1
    env.ssil_intensity=1.46
    env.ssr_max_steps=128
    env.ssr_depth_tolerance=.16
    env.adjustment_enabled=true
    env.adjustment_contrast=1.008
    env.adjustment_saturation=.91
    sun.rotation_degrees=Vector3(-47,31,0)
    sun.shadow_enabled=true
    sun.directional_shadow_max_distance=89
    sun.shadow_bias=.033
    sun.shadow_normal_bias=.63
    add_child(sun)
    for spec in data.lights:
        var light := OmniLight3D.new()
        light.position=spec[0]
        light.light_color=spec[1]
        light.light_energy=spec[2]*.84
        light.light_specular=.21 if spec[3]<4.5 else .59
        light.omni_range=spec[3]
        light.omni_attenuation=1.38
        light.shadow_enabled=spec[4]
        light.shadow_bias=.032
        light.shadow_normal_bias=.115
        light.light_size=.056
        light.light_volumetric_fog_energy=.51
        light.distance_fade_enabled=true
        light.distance_fade_begin=78 if spec[3]>8. else 26
        light.distance_fade_length=12
        light.distance_fade_shadow=13
        add_child(light)
        lamps.append(light)
    var opts:=OS.get_cmdline_user_args()
    dlss=can_dlss and not opts.has("--native")
    path_traced=has_rt and dlss and not opts.has("--raster")
    balanced=opts.has("--balanced")
    var adapter:=RenderingServer.get_video_adapter_name()
    var preset_ultra:=path_traced and ("RTX 5090" in adapter or "RTX 4090" in adapter) and not "Laptop" in adapter
    ultra=not balanced and (opts.has("--ultra") or (preset_ultra and not opts.has("--quality")))
    quality()

func settings_text()->String:
    var label := "패스 트레이싱 · DLSS RR" if path_traced else ("Forward+ · DLSS" if dlss else ("Forward+ · FSR 2" if balanced else "Forward+ · TAA"))
    if rtao_enabled:label+=" · RTAO"
    return ("울트라  " if ultra else ("성능  " if balanced else "높음  "))+label+"　"+str(roundi(get_viewport().scaling_3d_scale*100))+"%"

func quality():
    var vp := get_viewport()
    if active_pipeline and can_dlss:
        # Streamline retains the previous history buffers while frames are in flight.
        # Readback flushes Vulkan work once at a mode change, never during play.
        # This also fences the last use of the old ray-tracing shader variant.
        vp.get_texture().get_image()
    active_pipeline=true
    if has_rt:
        env.set("pathtracing_enabled",path_traced)
        env.set("pathtracing_max_bounces",3 if ultra else 2)
        env.set("pathtracing_samples_per_pixel",2 if ultra else 1)
        env.set("pathtracing_denoiser",1)
        print("RT samples ",env.get("pathtracing_samples_per_pixel")," bounces ",env.get("pathtracing_max_bounces"))
    if dlss or balanced: vp.use_taa=false
    if dlss:
        vp.set("scaling_3d_mode",ClassDB.class_get_integer_constant("Viewport","SCALING_3D_MODE_DLSS"))
        vp.scaling_3d_scale=.58 if balanced else (1.0 if ultra else .667)
    else:
        vp.scaling_3d_mode=Viewport.SCALING_3D_MODE_FSR2 if balanced else Viewport.SCALING_3D_MODE_BILINEAR
        vp.scaling_3d_scale=.72 if balanced else (1.25 if ultra else 1.)
        if not balanced: vp.use_taa=true
    apply_ao()
    env.ssil_enabled=not path_traced and not balanced
    env.ssr_enabled=not path_traced
    env.ssr_max_steps=176 if ultra else (74 if balanced else 128)
    env.volumetric_fog_enabled=not balanced and not path_traced
    weather()
    print("PROFILE ",settings_text()," | scale_mode=",vp.scaling_3d_mode, " PT=",env.get("pathtracing_enabled"))

func apply_ao():
    # Only the patched RTX renderer registers this parameter. Keep Forward+
    # free of ray queries, and leave the static contact bake independent.
    var supported:=has_rt and ProjectSettings.has_setting(RTAO_SETTING)
    rtao_enabled=supported and path_traced and ambient_occlusion and not OS.get_cmdline_user_args().has("--no-rtao")
    if supported:
        ProjectSettings.set_setting(RTAO_SETTING,RTAO_STRENGTH if rtao_enabled else 0.)
    env.ssao_enabled=ambient_occlusion and not path_traced
    env.ssao_radius=.68 if balanced else .94
    env.ssao_intensity=2.02 if balanced else 2.4
    for mat in [surface,branches,cloth,glazing]:
        mat.set_shader_parameter("contact_ao",float(ambient_occlusion))
        mat.set_shader_parameter("traced_contact",.54 if path_traced else 0.)
    print("AO ",ambient_occlusion," | SSAO ",env.ssao_enabled," | RT ",path_traced," | RTAO ",ProjectSettings.get_setting(RTAO_SETTING,0.))

func weather():
    var day := 1.0 if daylight else 0.0
    sky_material.set_shader_parameter("daylight",day)
    env.fog_density=lerpf(.00218,.00098,day)
    sun.light_color=Color("93b6e2").lerp(Color("ffe3b5"),day)
    sun.light_energy=lerpf(.68,2.05,day)
    var warm:=daylight and afternoon
    sun.rotation_degrees=Vector3(-31,-52,0) if warm else Vector3(-47,31,0)
    sky_material.set_shader_parameter("afternoon",float(warm))
    sky_material.set_shader_parameter("sun_direction",sun.global_basis.z)
    sun.directional_shadow_max_distance=248 if afternoon else 100
    if warm:
        sun.light_energy=2.02
        sun.light_color=Color("ffdb9e")
        env.fog_density=.00062
    sun.light_angular_distance=1.75
    env.ambient_light_color=Color("8aa2c2").lerp(Color("c0cde3"),day)
    env.ambient_light_energy=lerpf(.57,.855,day)
    env.background_energy_multiplier=lerpf(.65,1.13,day)
    env.fog_light_color=Color("637a8d").lerp(Color("adbaca"),day)
    if warm:
        env.fog_light_color=Color("c6b398")
        env.ambient_light_energy=.676
        env.background_energy_multiplier=.96
    env.fog_light_energy=lerpf(.57,.73,day)
    env.tonemap_exposure=(1.09 if not path_traced else 1.35)*lerpf(1.,.80,day)
    if warm:env.tonemap_exposure*=.916
    for mat in [surface,glazing]:
        mat.set_shader_parameter("daylight",day)
        mat.set_shader_parameter("wetness",1.0 if raining else .19)
        mat.set_shader_parameter("lamps",.95 if not path_traced else 1.10)
    cloth.set_shader_parameter("wetness",1.0 if raining else .19)
    cloth.set_shader_parameter("sunlight",day)
    branches.set_shader_parameter("sun_strength",day)
    branches.set_shader_parameter("wetness",1.0 if raining else .19)
