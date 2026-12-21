shader_type spatial;
render_mode unshaded,cull_disabled,shadows_disabled,depth_draw_never,fog_disabled;
uniform vec3 hue : source_color;
uniform float amount=.16;
uniform float drift=0.;
float h(vec2 p){
    vec3 a=fract(vec3(p.xyx)*.1031);
    a+=dot(a,a.yzx+33.33);
    return fract((a.x+a.y)*a.z);
}
float fog_noise(vec2 p){
    vec2 f=fract(p),i=floor(p);
    f=f*f*(3.-2.*f);
    return mix(mix(h(i),h(i+vec2(1.,0.)),f.x),mix(h(i+vec2(0.,1.)),h(i+1.),f.x),f.y);
}
void fragment(){
    float life=TIME*.18+drift;
    vec2 p=UV*vec2(3.,2.)+vec2(.28*life,.72*life);
    float f=fog_noise(p)+.51*fog_noise(p*2.13+life*.17)+.21*fog_noise(p*5.3);
    vec2 d=(UV-.5)*2.;
    d.x+=sin(life+UV.y*4.)*.087;
    float rim=1.-smoothstep(.13,1.,dot(d,d));
    ALBEDO=hue;
    ALPHA=amount*rim*clamp(f-.14,0.,1.3)*smoothstep(1.68,5.1,length(VERTEX));
}
