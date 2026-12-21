shader_type spatial;
render_mode cull_disabled, diffuse_burley, specular_schlick_ggx;

uniform sampler2D sprays : source_color, filter_linear_mipmap_anisotropic, repeat_disable;
uniform float sun_strength=0.;
uniform float wetness=0.;
uniform float contact_ao=1.;
uniform float traced_contact=0.;

void fragment(){
    vec4 cutout=texture(sprays,UV);
    ALPHA=cutout.a;
    ALPHA_SCISSOR_THRESHOLD=.41;
    vec3 foliage=pow(COLOR.rgb,vec3(2.2));
    float coverage=mix(1.,COLOR.a,contact_ao);
    vec3 pigment=cutout.rgb*foliage*vec3(1.15,1.08,1.35);
    ALBEDO=pigment*mix(1.,coverage,traced_contact)*(.99-.144*wetness);
    // A small transmitted component keeps the underside of a sunlit
    // canopy legible without the deep green turning luminous at night.
    EMISSION=pigment*coverage*(.028+.146*sun_strength);
    AO=coverage;
    AO_LIGHT_AFFECT=.28*contact_ao;
    ROUGHNESS=.79-.177*wetness;
    SPECULAR=.205;
}

