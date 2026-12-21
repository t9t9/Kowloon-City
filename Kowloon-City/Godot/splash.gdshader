shader_type spatial;
render_mode blend_add,unshaded,cull_disabled,shadows_disabled,depth_draw_never,fog_disabled;

// Pairs of tangent-aligned ribbons follow ballistic droplet trajectories.
// The y range of any one emitter is bounded by its own walkable surface.
varying float brightness;
void vertex(){
    float u=fract(TIME*(.83+.54*COLOR.b)+COLOR.r);
    float phase=clamp(u*4.5,0.,1.);
    float angle=6.283185*COLOR.g;
    vec3 dir=vec3(cos(angle),0.,sin(angle));
    vec3 right=vec3(dir.z,0.,-dir.x);
    float t=clamp(phase-(1.-UV.y)*.155,0.,1.);
    VERTEX+=dir*t*(.061+.075*COLOR.b);
    VERTEX.y+=4.*t*(1.-t)*(.026+.046*COLOR.b);
    VERTEX+=right*(UV.x-.5)*.013;
    brightness=(1.-smoothstep(.34,.97,phase))*smoothstep(0.,.12,phase);
}
void fragment(){
    float dist=length(VERTEX);
    ALBEDO=mix(vec3(.36,.53,.69),vec3(.86,.65,.39),COLOR.r);
    ALPHA=brightness*(1.-abs(UV.x*2.-1.))*(1.-smoothstep(3.,13.,dist))*.53;
}
