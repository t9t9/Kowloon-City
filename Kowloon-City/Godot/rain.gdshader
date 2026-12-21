shader_type spatial;
render_mode blend_add,unshaded,cull_disabled,depth_draw_never,shadows_disabled,fog_disabled;
uniform float height=10.0;
uniform float rain_alpha=.23;
varying vec3 glint;
void vertex(){
    float v=fract(TIME*(10.+COLOR.g*3.)/height+COLOR.r);
    VERTEX.y+=(1.-v)*height;
    VERTEX.x+=.045*v*height;
    vec3 world=(MODEL_MATRIX*vec4(VERTEX,1.)).xyz;
    // Lamplight is broken into short warm glints as it meets each streak.
    float low=1.-smoothstep(2.7,6.7,world.y);
    float shop=low*smoothstep(.05,1.3,abs(world.x))*(.5+.5*sin(world.z*1.23+1.7));
    glint=mix(vec3(.44,.67,.94),vec3(1.57,.79,.27),shop);
    glint*=.52+.54*COLOR.b+.17*sin(world.y*1.47+world.z);
}
void fragment(){
    ALBEDO=glint;
    float w=1.-abs(2.*UV.x-1.);
    float v=1.-abs(2.*UV.y-1.);
    float range=length(VERTEX);
    ALPHA=rain_alpha*w*v*COLOR.b*smoothstep(.47,1.62,range)*(1.-smoothstep(12.,37.,range));
}
