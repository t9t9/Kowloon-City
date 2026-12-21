shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;

uniform sampler2D plaster : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform float wetness = 0.0;
uniform float traced_contact = 0.0;
uniform float contact_ao = 1.0;
uniform float breeze = 1.0;
uniform float sunlight = 0.0;

// Both sides share UV, angle and phase. UV2.y stores 16 * cut + 8 * stripe + phase.
void vertex(){
    float v=clamp(UV.y,0.,1.);
    float weight=v*v*(1.53-.53*v);
    float seed=mod(UV2.y,8.);
    vec3 outward=vec3(sin(UV2.x),0.,cos(UV2.x));
    vec3 along=vec3(outward.z,0.,-outward.x);
    float wave=dot(VERTEX,vec3(.44,.23,.37));
    float air=.71+.18*sin(TIME*.71-wave)+.11*cos(TIME*.37+wave*.8);
    float swing=TIME*1.48-wave+seed*.46-.87*v;
    float ripple=2.76*TIME+seed-3.2*v+UV.x*4.6;
    float twist=2.1*wave-TIME*2.16+2.1*UV.x;
    float wind=sin(swing)+.245*sin(ripple)+.10*cos(twist);
    float strength=breeze*(1.-.23*wetness)*air;
    float depth=strength*weight*.063*wind;
    float sideways=.017*strength*weight*sin(swing*.74+seed);
    VERTEX+=outward*depth+along*sideways;
    VERTEX.y+=.85*depth*depth+.004*weight*strength*sin(ripple);

    // Carry the smooth base normal through the bend. The wind is nearly
    // constant across a shirt, so use its local UV slopes for the correction.
    float dv=strength*.063*(v*(3.06-1.59*v)*wind-weight*(.87*cos(swing)+.784*cos(ripple)));
    float du=strength*.063*weight*(1.127*cos(ripple)-.21*sin(twist));
    NORMAL=normalize(NORMAL+dot(NORMAL,outward)*(vec3(0.,dv*1.28,0.)-along*du*1.96));
    TANGENT=normalize(TANGENT-NORMAL*dot(TANGENT,NORMAL));
}

// Coverage of a narrow woven line, including its subpixel fade. Use a
// projected pixel footprint so the same filtering works in RTX hit shaders.
float band(float distance_to_line,float width,float aa){
    return (1.-smoothstep(width-aa,width+aa,abs(distance_to_line)))*min(1.,width/aa);
}

void fragment(){
    float facing=clamp(abs(dot(NORMAL,VIEW)),.16,1.);
    float px=2.*length(VERTEX)/max(1.,VIEWPORT_SIZE.y*abs(PROJECTION_MATRIX[1][1]));
    float aa=clamp(.76*px/facing,.00015,.095);
    float kind=floor(UV2.y/16.);
    float seed=mod(UV2.y,8.);
    bool shirt=kind==1.;
    bool pants=kind==2.;
    vec2 uv=UV;
    float x=abs(uv.x-.5);
    float edge=min(.5-x,1.-uv.y);
    float trim=0.;
    if(shirt){
        // Binding around the neck, the shoulder seam and sleeve openings.
        float armhole=10./28.;
        float collar=1.-smoothstep(.124,.172,x);
        trim=collar*(1.-smoothstep(.022-aa,.043+aa,uv.y));
        float cuff=smoothstep(armhole-aa,armhole+aa,x)*band(.298-uv.y,.011,aa);
        trim=max(trim,cuff);
        trim+=.38*band(x-armhole,.003,aa)*(1.-smoothstep(.25,.35,uv.y));
        if(uv.y>.31)edge=min(edge,armhole-x);
    }else if(pants){
        trim=band(uv.y-.028,.025,aa);
        if(uv.y>.31)edge=min(edge,x);
    }else{
        float border=min(uv.y,1.-uv.y);
        trim=.68*band(border-.061,.011,aa)+.54*band(border-.085,.003,aa);
    }
    float hem=band(edge-.009,.009,aa);
    float stitch=band(edge-.018,.0018,aa);
    float stripe=0.;
    if(mod(UV2.y,16.)>7.){
        float r=abs(fract(uv.y*12.)-.5);
        stripe=mix(.29,band(r,.145,aa*12.+.022),1.-smoothstep(.009,.031,aa));
    }

    // Warp and weft disappear gradually as their period approaches a pixel.
    float weave=sin(uv.x*955.)*cos(uv.y*1445.)*(1.-smoothstep(.0007,.0023,aa));
    float grain=texture(plaster,uv*1.22+vec2(seed,.37*seed)).g;
    vec3 dye=pow(max(COLOR.rgb,vec3(0.)),vec3(2.2));
    float ao=mix(1.,clamp(COLOR.a,.28,1.),contact_ao);
    float border=1.-.26*trim-.152*hem+.108*stitch;
    float fibers=.875+.34*grain+.055*weave;
    vec3 cotton=dye*fibers*(1.-.226*stripe)*border;
    // A soft edge sheen on the dry nap, with more subdued highlights in rain.
    float nap=pow(1.-facing,3.)*(1.-.55*wetness);
    ALBEDO=(cotton*.78+sqrt(cotton)*nap*.17)*mix(1.,ao,traced_contact);
    // Low, diffuse transmission through the shaded side of a thin weave.
    EMISSION=cotton*ao*(.014+.095*sunlight)*(pants?.44:1.)*(1.-.38*wetness);
    ROUGHNESS=.91-.113*wetness-.053*trim;
    SPECULAR=.16;
    AO=ao;
    AO_LIGHT_AFFECT=.26*contact_ao;
}
