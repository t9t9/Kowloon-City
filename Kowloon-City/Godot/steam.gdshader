shader_type spatial;
render_mode unshaded,cull_disabled,depth_draw_never,shadows_disabled;
float hash(vec2 p){
    vec3 a=fract(vec3(p.xyx)*.1031);
    a+=dot(a,a.yzx+33.33);
    return fract((a.x+a.y)*a.z);
}
float snoise(vec2 p){
    vec2 v=fract(p),id=floor(p);
    v=v*v*(3.-2.*v);
    return mix(mix(hash(id),hash(id+vec2(1,0)),v.x),mix(hash(id+vec2(0,1)),hash(id+1.),v.x),v.y);
}
void fragment(){
    float h=1.-UV.y;
    vec2 p=vec2(UV.x*4.,UV.y*3.+TIME*.6);
    float f=snoise(p+vec2(TIME*.16,0.));
    float g=snoise(p*2.51+f*2.)*.65+snoise(p*6.13+f)*.35;
    float flow=sin(h*4.2-TIME*1.2)*.065*h+(f-.5)*.28;
    float edge=abs(UV.x-.5+flow)/(.16+h*.4);
    ALBEDO=vec3(.9,.76,.56);
    ALPHA=clamp((g+.33*f-.29)*.68,0.,.54)*(1.-smoothstep(.14,1.,edge))*(1.-smoothstep(.18,.98,h))*smoothstep(0.,.078,h);
}
