shader_type sky;
render_mode use_debanding;

uniform float daylight = 0.;
uniform float afternoon = 0.;
uniform vec3 sun_direction = vec3(0.,1.,0.);

void sky(){
    // A clear dome in linear radiance, also used for glass and puddle reflections.
    float up = clamp(EYEDIR.y,0.,1.);
    float towards = max(dot(EYEDIR,sun_direction),0.);
    vec3 horizon = mix(vec3(.236,.298,.429),vec3(.807,.937,1.112),daylight);
    vec3 zenith = mix(vec3(.032,.082,.176),vec3(.117,.37,.841),daylight);
    horizon = mix(horizon,vec3(1.16,.93,.701),afternoon);
    float air = exp(-3.72*up);
    vec3 dome = mix(zenith,horizon,air);
    vec3 solar = mix(vec3(1.,.894,.696),vec3(1.,.678,.342),afternoon);
    dome += solar*daylight*(.235*pow(towards,7.)+.51*pow(towards,63.));
    dome += vec3(.145,.067,.033)*(1.-daylight)*air*pow(towards,3.);
    COLOR = mix(horizon*.37,dome,smoothstep(-.19,.012,EYEDIR.y));
}
