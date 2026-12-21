shader_type spatial;
uniform sampler2D cloth : source_color, filter_linear_mipmap_anisotropic;
uniform sampler2D details : hint_normal, filter_linear_mipmap_anisotropic;
uniform sampler2D orm : filter_linear_mipmap_anisotropic;
uniform float phase=0.0;
uniform float glance=1.0;
void vertex(){
    // Positions are in the imported asset's local space, normalized to about 1.9 m.
    float breath=sin(phase+TIME*1.84);
    float chest=smoothstep(.02,.5,VERTEX.y);
    float angle=(sin(TIME*.77+phase)+.34*sin(TIME*2.06+phase))*.133*glance*smoothstep(.53,.69,VERTEX.y);
    mat2 turn=mat2(vec2(cos(angle),-sin(angle)),vec2(sin(angle),cos(angle)));
    VERTEX.xz=turn*VERTEX.xz;
    NORMAL.xz=turn*NORMAL.xz;
    VERTEX.y+=chest*.004*breath;
    VERTEX.x+=chest*.007*sin(TIME*.86+phase);
    VERTEX.z+=.009*chest*breath;
}
void fragment(){
    vec3 packed=texture(orm,UV).rgb;
    ALBEDO=texture(cloth,UV).rgb*.81;
    NORMAL_MAP=texture(details,UV).rgb;
    AO=packed.r;
    ROUGHNESS=clamp(packed.g,.36,.94);
    METALLIC=packed.b*.46;
}
