shader_type canvas_item;
render_mode unshaded;

void fragment() {
    vec2 p=UV;
    float curtain=1.-smoothstep(.20,.62,p.x);
    float corners=smoothstep(.22,.76,length(p-vec2(.62,.51)));
    float edges=smoothstep(.33,.54,abs(p.y-.5));
    float logo=1.-smoothstep(.16,.34,length((p-vec2(.35,.36))*vec2(1.,1.27)));
    float density=.034+.60*curtain+.22*corners+.13*edges+.26*logo;
    vec2 grain=floor(FRAGCOORD.xy*.67);
    float dust=fract(52.982*fract(dot(grain,vec2(.06711056,.00583715))))-.5;
    COLOR=vec4(vec3(.008,.036,.038)+dust*.018,clamp(density,0.,.93));
}

