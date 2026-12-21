shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;

uniform sampler2D ph_damp_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_damp_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_damp_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_render_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_render_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_render_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_ceramic_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_ceramic_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_ceramic_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_oxide_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_oxide_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_oxide_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_iron_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_iron_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_iron_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_wood_color : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_wood_normal : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D ph_wood_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D plaster : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D concrete : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D concrete_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D concrete_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D zinc : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D zinc_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D zinc_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D asphalt : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D asphalt_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D asphalt_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D stalls : source_color, filter_linear_mipmap_anisotropic;
uniform sampler2D paper : source_color, filter_linear_mipmap_anisotropic;
uniform sampler2D neon : filter_linear_mipmap_anisotropic;
uniform sampler2D boards : filter_linear_mipmap_anisotropic;
uniform sampler2D tenements : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D inscriptions : source_color, filter_linear_mipmap_anisotropic;
uniform sampler2D turf : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D turf_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D turf_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D stone : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D stone_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D stone_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D clay : source_color, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D clay_n : hint_normal, filter_linear_mipmap_anisotropic, repeat_enable;
uniform sampler2D clay_arm : filter_linear_mipmap_anisotropic, repeat_enable;
uniform float wetness = 1.0;
uniform float daylight = 0.0;
uniform float lamps = 1.0;
uniform float contact_ao = 1.0;
uniform float traced_contact = 0.0;

float hash21(vec2 v) {
    vec3 a = fract(v.xyx*vec3(0.1031,0.11369,0.13787));
    a+=dot(a,a.yzx+19.19);
    return fract((a.x+a.y)*a.z);
}
float noise(vec2 p) {
    vec2 k=floor(p),f=fract(p);
    f=f*f*(3.0-2.0*f);
    return mix(mix(hash21(k),hash21(k+vec2(1,0)),f.x),mix(hash21(k+vec2(0,1)),hash21(k+vec2(1)),f.x),f.y);
}
vec2 rain_rings(vec2 p,float elapsed) {
    vec2 grid=floor(p);
    float n=hash21(grid);
    vec2 d=fract(p)-vec2(.28,.28)-vec2(n,hash21(grid+8.0))*.44;
    float phase=fract(elapsed*1.47+n*12.0);
    float radius=length(d);
    float wave=radius-phase*.287;
    return (d/max(radius,.001))*cos(wave*193.0)*exp(-abs(wave)*53.0)*(1.0-phase);
}
void fragment() {
    int m=int(UV2.x+.5);
    float arg=UV2.y;
    vec3 tint=pow(max(COLOR.rgb,vec3(0.0)),vec3(2.2));
    vec3 albedo=tint;
    float rough=.68;
    float metal=0.0;
    vec3 emit=vec3(0.0);
    vec3 nm=vec3(.5,.5,1.0);
    float bump=1.0;
    float occlusion=1.0;
    vec2 p=UV;
    if(m==44){
        vec2 bark=p*vec2(6.2,.69);
        float scale=noise(bark*2.2);
        float splits=noise(bark*4.8+vec2(scale*2.,0.));
        float grain=texture(concrete,p*vec2(3.75,.972)).r;
        float lichen=texture(plaster,p*.69).g;
        albedo=tint*(.48+grain+scale*.59+splits*.43)*(1.-.29*wetness);
        albedo=mix(albedo,vec3(.089,.124,.043),.46*smoothstep(.28,.53,lichen));
        nm=texture(concrete_n,p*vec2(2.67,.68)).rgb;
        nm.x+=.39*(splits-.5);
        rough=.88-.23*wetness;
        bump=1.43;
    } else if(m==36 || m==37) {
        // Decomposed granite, compacted soil and tufts of sunburned grass.
        // Both road ruts follow a single curving track across the lot.
        vec2 axis=vec2(.812,.584);
        vec2 lane=vec2(dot(p,axis),dot(p,vec2(-axis.y,axis.x)));
        float mottling=noise(p*.091)*.53+noise(p*.409)*.29+noise(p*2.57)*.18;
        vec2 rot=vec2(p.x*.724+p.y*.69,p.y*.724-p.x*.69);
        vec3 pebble=texture(asphalt,p*.52).rgb;
        vec3 grit=texture(concrete,rot*.312).rgb;
        float grit2=texture(plaster,rot*.117).g;
        float track=abs(lane.y-69.66+1.25*sin(lane.x*.088)+.008*lane.x);
        float contact=abs(track-.823+.053*noise(lane*.81));
        float rut=(1.-smoothstep(.047,.165,contact))*(.31+.65*noise(lane*vec2(.183,4.)))*float(m==36);
        float trail=m==36?1.-smoothstep(1.2,4.81,track+mottling):0.;
        float damp=1.-smoothstep(.25,.561,mottling+grit2*.18-.117*rut);
        float dust=smoothstep(.31,.72,mottling);
        float park=smoothstep(-26.,-9.,p.x+5.*(mottling-.51))*smoothstep(37.,44.,p.y);
        float grass=smoothstep(.37,.69,mottling+grit2*.35)*park;
        vec3 mixsoil=mix(vec3(.37,.277,.197),vec3(1.18,1.01,.844),dust);
        float grains=.499+pebble.r*1.47+grit.r*1.12;
        vec3 sand=vec3(.435,.248,.136);
        albedo=sand*mixsoil*grains*(.81+.27*trail-.44*rut);
        albedo*=.79+noise(p*5.)*.34;
        albedo=mix(albedo,vec3(.119,.106,.089)*grains,(1.-smoothstep(-36.,-29.,p.y+3.2*mottling)));
        albedo=mix(albedo,vec3(.084,.097,.024)*grains,grass*.86);
        vec2 soil_uv=p*.353+vec2(.17,.72);
        vec2 lawn_uv=rot*.233;
        vec3 earth=texture(clay,soil_uv).rgb;
        vec3 sod=texture(turf,lawn_uv).rgb;
        vec3 fill=texture(turf,p*.074+vec2(.16,.47)).rgb;
        float green=smoothstep(.31,.68,mottling+fill.g*.394-.03)*park;
        vec3 field=sod*vec3(.806,1.07,.69)*(.742+.453*noise(rot*.58)+fill.g*.88);
        vec3 dirt=earth*vec3(1.08,.851,.65)*(.78+.62*dust);
        albedo=mix(albedo,dirt,.37+.24*dust);
        albedo=mix(albedo,field,green*.93);
        albedo*=1.-wetness*(.26+.42*damp);
        albedo*=1.-.48*rut;
        vec3 orm=mix(texture(clay_arm,soil_uv).rgb,texture(turf_arm,lawn_uv).rgb,green);
        vec2 ground_detail=mix(texture(clay_n,soil_uv).rg,texture(turf_n,lawn_uv).rg,green);
        nm.xy=ground_detail+(texture(asphalt_n,p*.95).rg-.5)*.54;
        float puddle=smoothstep(.61,.975,damp)*smoothstep(.31,.978,wetness)*(1.-.71*green);
        nm.xy=mix(nm.xy,vec2(.5)+.052*rain_rings(p*2.4,TIME),puddle);
        bump=1.13-.28*trail+.43*green;
        rough=mix(.27+.639*orm.g-.16*wetness-.15*rut,.164,puddle);
        occlusion=orm.r;
    } else if(m==38 || m==42){
        // The same world-space rock layers continue over the banks and
        // projecting outcrops. Select the projection by actual slope.
        vec3 wp=(INV_VIEW_MATRIX*vec4(VERTEX,1.)).xyz;
        vec3 n=normalize(mat3(INV_VIEW_MATRIX)*NORMAL);
        vec3 blend=pow(abs(n),vec3(4.));
        blend/=max(.001,blend.x+blend.y+blend.z);
        vec2 coord=vec2(wp.x+.28*wp.z,-wp.y+.118*wp.x);
        vec2 shelf=wp.xz*.208;
        vec2 front=coord*.213;
        vec2 flank=vec2(wp.z,-wp.y+.21*wp.z)*.214;
        vec3 rock=texture(stone,front).rgb*blend.z+texture(stone,flank).rgb*blend.x+texture(stone,shelf).rgb*blend.y;
        float wetband=noise(vec2(wp.x*.63+wp.z*.44,wp.y*.072));
        float beds=.64+.36*noise(coord*vec2(.47,1.8)+wetband*.56);
        vec3 chips=texture(stone,shelf*.316+vec2(.27,.19)).rgb;
        float mass=noise(wp.xz*.047)*.61+noise(wp.xz*.125)*.27+noise(wp.xz*.593)*.12;
        vec3 native=texture(turf,wp.xz*.076).rgb;
        vec3 patina=texture(turf,wp.xz*.239+mass*.27).rgb;
        vec3 mineral=(rock*.81+chips*.45)*(.65+beds*.74);
        mineral=mix(mineral,vec3(dot(mineral,vec3(.3,.56,.14))),.27);
        float moss=smoothstep(.54,.79,mass+.17*wetband+.09*n.y);
        if(m==42){
            float slope=1.-abs(n.y);
            float scree=.38*(mass-.5)+.154*(wetband-.48)+.101*noise(wp.xz*1.37);
            float cliff=smoothstep(.287,.549,slope+scree+.056*chips.r);
            vec3 forest=mix(vec3(.008,.023,.017),vec3(.057,.102,.052),mass);
            forest*=.143+1.28*native.g+1.37*patina.g+.78*noise(wp.xz*.48)+.39*noise(wp.xz*1.67);
            vec3 ridge=vec3(.261,.326,.351)*mineral*mix(.56,1.32,wetband);
            albedo=mix(forest,ridge,cliff*(1.-moss*.28));
            float far=smoothstep(185.,439.,length(wp.xz));
            albedo=mix(albedo,vec3(.065,.107,.146),far*.37);
            emit=vec3(.068,.126,.175)*far*(.085+.43*daylight);
        } else {
            float bank=-wp.z-65.-wp.x*.062-3.4*sin(wp.x*.072);
            float rainforest=smoothstep(16.4,26.,bank+4.6*mass)*step(.05,wp.y);
            float stain=(.12+.32*wetness)*smoothstep(.46,.89,wetband);
            albedo=mineral*vec3(1.18,1.04,.916)*(1.-stain);
            albedo=mix(albedo,vec3(.045,.068,.024)*(.49+native.g*3.12),max(.36*moss,rainforest));
            if(wp.z> -50.)albedo*=tint*1.77+.24;
        }
        vec3 arm=texture(stone_arm,front).rgb*blend.z+texture(stone_arm,flank).rgb*blend.x+texture(stone_arm,shelf).rgb*blend.y;
        vec2 detail=texture(stone_n,front).rg*blend.z+texture(stone_n,flank).rg*blend.x+texture(stone_n,shelf).rg*blend.y;
        nm.xy=detail;
        bump=m==38?1.31:1.15;
        albedo*=1.-.246*wetness;
        rough=clamp(.32+.65*arm.g-.196*wetness,.34,.96);
        occlusion=arm.r;
    } else if(m==39) {
        float wear=texture(plaster,p*.155).r;
        float streak=texture(plaster,p*vec2(.513,.061)).g;
        float bloom=smoothstep(.03,.35,streak*.81+wear*.19);
        albedo=tint*(.49+.214*bloom+.395*wear)*(1.-wetness*.121);
        nm=texture(concrete_n,p*.39).rgb;
        bump=.52;
        rough=.76;
    } else if(m==40){
        float joint=1.-smoothstep(.0,.039,abs(fract(p.y*.64)-.51));
        float grit=texture(asphalt,p*vec2(1.41,.381)).g;
        float weather=texture(plaster,p*vec2(.46,.123)).g;
        albedo=tint*(.47+1.42*grit+.72*weather);
        if(arg>2.5 && arg<3.5){
            float line=(1.-smoothstep(.007,.013,abs(p.x-.5)))*step(.56,fract(p.y*.168));
            float side=step(.469,abs(p.x-.5));
            albedo=mix(albedo,vec3(.63,.52,.34),max(line,side*.72)*(.53+.9*grit));
        } else if(arg>3.5){
            float track=abs(abs(p.x-.5)-.163);
            float packed=texture(concrete,p*vec2(2.04,.334)).g;
            albedo=tint*(.54+1.62*packed+grit*.61)*(.83+.36*noise(vec2(p.x*16.,p.y*.65))-.242*(1.-smoothstep(.012,.036,track)));
            albedo*=1.-wetness*.35;
            albedo*=.48+.52*smoothstep(0.,12.,p.y);
        } else if(arg>=.5) albedo*=1.-joint*.292;
        nm=texture(asphalt_n,p*vec2(1.41,.381)).rgb;
        rough=.762-.44*wetness;
        bump=.61;
    } else if(m==41){
        float freckle=texture(plaster,p*.72).g;
        float small=texture(concrete,p*2.19).g;
        albedo=tint*(.48+.686*freckle+small*.694);
        albedo*=.64+.459*noise(p*2.21);
        albedo*=.82+.35*smoothstep(.21,.46,texture(plaster,p*3.9).g);
        nm=texture(concrete_n,p*.983).rgb;
        bump=1.66;
        rough=.77-.21*wetness;
    } else if(m==43){
        vec3 grains=texture(asphalt,p*.264).rgb;
        float wear=texture(plaster,p*.131).g;
        float seams=max(abs(fract(p.y*.16)-.5),abs(fract(p.x*.169)-.5));
        albedo=tint*(.59+grains*1.62+wear*.49)*(1.-.24*smoothstep(.492,.498,seams));
        albedo*=1.-wetness*.32;
        // Fade the service yards into the continuous wooded ridge, including
        // the sections of the outer terrain grid with larger cells.
        float foothill=smoothstep(155.,209.,length(p)+14.*(noise(p*.07)-.5));
        float scrub=smoothstep(105.,142.,p.x+11.*noise(p*.11))*smoothstep(52.,97.,p.y);
        albedo=mix(albedo,vec3(.019,.035,.016)*(.47+grains.g+noise(p*.41)),max(foothill,scrub));
        rough=.75-.46*wetness;
        nm=texture(asphalt_n,p*.264).rgb;
        bump=.62;
    } else if(m==30 || m==35) {
        // Lime plaster loses pigment below open slab edges. Vertical runoff,
        // fine exposed aggregate and the old render use unrelated repeats.
        vec3 stucco=texture(plaster,p/4.49).rgb;
        vec3 cast_wall=texture(concrete,p/2.64).rgb;
        float wash=texture(plaster,p*vec2(.497,.078)).g;
        float drip=texture(plaster,p*vec2(1.24,.132)+.24).g;
        float deep=1.-smoothstep(.061,.155,stucco.g*.57+wash*.28+drip*.15);
        float running=1.-smoothstep(.078,.205,.65*drip+.35*wash);
        float grain=clamp(.49+stucco.g*.77+cast_wall.g*.7,.45,1.26);
        albedo=tint*grain*mix(vec3(1.),vec3(.31,.34,.32),deep);
        albedo*=1.-(.13+.13*wetness)*running;
        albedo=mix(albedo,cast_wall*vec3(.51,.48,.4),smoothstep(.71,1.,deep)*.59);
        if(m==35) {
            vec2 tile=abs(fract(p*vec2(7.6,13.8))-.5);
            float joint=smoothstep(.425,.492,max(tile.x,tile.y));
            albedo*=1.-.39*joint;
            rough=.246+.26*joint+.29*running;
        } else {
            rough=.76-.28*wetness*running;
        }
        nm=texture(concrete_n,p*.42).rgb;
        nm.xy+=(texture(zinc_n,p*.36).xy-.5)*(.082+.28*deep);
        bump=.84+deep*.73;
        occlusion=1.-.32*deep;
    }else if(m==31) {
        vec3 rust=texture(zinc,p*.68).rgb;
        vec3 patina=texture(plaster,p*.76).rgb;
        float wear=smoothstep(.138,.39,rust.r-rust.g-.33*patina.r)*.83;
        albedo=mix(tint*(.86+patina.r*.87),rust*.52,wear);
        metal=.24+.39*wear;
        rough=.36+.42*wear-.109*wetness;
        nm=texture(zinc_n,p*.68).rgb;
        bump=.17+.47*wear;
    }else if(m==32) {
        // A swung-out casement reflects the street. The room itself lies
        // behind the fixed opening, in the separate glazing batches.
        float dust=texture(plaster,p*vec2(9.3,4.45)).g;
        float streak=texture(concrete,p*vec2(51.6,9.8)).r;
        albedo=tint*(.13+.3*dust+.14*streak);
        rough=.136+.24*dust+.11*streak;
        metal=.39;
        nm.xy+=(texture(concrete_n,p*vec2(36.,7.)).xy-.5)*.19;
    }else if(m==33 || m==34) {
        vec3 grit=texture(asphalt,p*.28).rgb;
        vec3 chip=texture(concrete,p*.37).rgb;
        float cut=texture(plaster,p*.21).r;
        vec2 join=abs(fract(p*vec2(.934,.348))-.5);
        float seam=m==33?smoothstep(.485,.497,max(join.x,join.y)):0.;
        albedo=tint*(.31+grit*1.46+chip*.88)*(.76+cut*.55)*(1.-seam*.57);
        rough=.82-.44*wetness*smoothstep(.064,.277,grit.r+cut*.43)+seam*.08;
        nm=texture(asphalt_n,p*.28).rgb;
        bump=.63;
    }else if(m==0 || m==15) {
        vec2 uv=p/3.92;
        vec3 wall=texture(plaster,uv).rgb;
        vec3 crete=texture(concrete,p*.43).rgb;
        vec3 orm=texture(concrete_arm,p*.43).rgb;
        // Overlapping water tracks and mineral blooms have different repeat lengths.
        float streaks=texture(plaster,p*vec2(.765,.119)+.63).g;
        float stains=texture(plaster,p*vec2(.233,.113)-.39).g;
        float chalk=smoothstep(.095,.31,wall.g*.77+stains*.23);
        float damp=1.-smoothstep(.085,.24,.57*streaks+.43*stains);
        float splash=exp(-5.2*abs(mod(p.y+1.75,3.5)-1.75));
        albedo=tint*mix(wall,crete,m==0?.23:.77)*(1.42+1.16*chalk);
        albedo*=mix(vec3(1.0),vec3(.43,.48,.405),damp*(.49+.39*wetness));
        albedo=mix(albedo,albedo*vec3(.49,.46,.41),splash*(.4+.42*damp));
        nm=texture(concrete_n,p*.43).rgb;
        nm.xy+=(texture(zinc_n,p*.36).xy-.5)*.18*(1.-chalk);
        rough=clamp(orm.g*.94+.04-wetness*(.12+.22*damp),.27,.92);
        bump=1.45;
        occlusion=orm.r*(1.-.22*damp);
    } else if(m==1 || m==2 || m==14) {
        vec2 uv=p*vec2(.48,.47)+.36;
        vec3 ox=texture(plaster,p*.71).rgb;
        vec3 sheet=texture(zinc,uv).rgb;
        vec3 orm=texture(zinc_arm,uv).rgb;
        float flake=smoothstep(.07,.18,ox.g);
        if(m==2){
            albedo=sheet*tint*2.31;
            nm=texture(zinc_n,uv).xyz;
            rough=orm.g*.61;
            metal=.64;
            occlusion=orm.r;
        } else if(m==1) {
            albedo=mix(ox*vec3(.81,.36,.14),tint*(ox*1.71+.59),flake);
            nm=texture(concrete_n,p*.57).rgb;
            bump=.45;
            rough=.69-.35*flake;
            metal=.19+.54*flake;
        } else {
            albedo=tint*(.86+ox*.59);
            rough=.13+.20*ox.g;
            metal=.82;
            nm=texture(concrete_n,p*.92).rgb;
            bump=.12;
        }
    } else if(m==4) {
        emit=tint*arg*lamps;
        rough=.19;
    } else if(m==5 || m==13) {
        // A thin film follows the rough aggregates. Only shallow depressions
        // reflect like smooth water. Broken paving joints have raised lips.
        vec2 uv=p*(m==13?.339:.233);
        vec3 debris=texture(asphalt,uv).rgb;
        vec3 orm=texture(asphalt_arm,uv).rgb;
        vec3 cement=texture(concrete,p*.487).rgb;
        vec2 tile=p*vec2(1.57,2.34);
        tile.x+=step(.5,fract(tile.y*.5))*.5;
        vec2 edge=fract(tile+.037*(debris.r-.32)+noise(p*11.)*.016)-.5;
        float seam=max(abs(edge.x),abs(edge.y));
        float crack=m==13?smoothstep(.477,.498,seam):0.;
        float lip=m==13?smoothstep(.449,.479,seam)*(1.-crack):0.;
        float level=hash21(floor(tile));
        float trough=noise(p*.71)*.38+noise(p*vec2(2.7,1.4))*.27+
                    noise(p*9.8)*.09+orm.g*.155+.105*level;
        float pool=wetness*smoothstep(.388,.515,trough);
        float film=wetness*(.41+.59*pool);
        albedo=tint*mix(debris,cement,m==13?.45:.035)*mix(1.77,.68,film)*(1.-.76*crack);
        albedo*=mix(.83,1.23,level);
        vec2 chips=texture(asphalt_n,uv).xy-.5;
        vec2 grain=texture(concrete_n,p*.94).xy-.5;
        vec2 ripples=rain_rings(p*3.08,TIME*1.42)+rain_rings(p*2.41+.42,TIME*1.73);
        nm.xy=.5+chips*mix(.85,.15,pool)+grain*mix(.61,.184,pool)+
              (ripples*.068*pool+grain*.116)*wetness+edge*.14*lip;
        rough=mix(.38*orm.g+.29,.069+.059*orm.g,pool)-.095*wetness*(1.-pool)+crack*.24;
        metal=.058+.15*film;
        if(m==5 && p.x< -16. && p.y>28.){
            float verge=1.-smoothstep(-56.,-21.,p.x+(noise(p*.38)-.49)*11.);
            float sand=noise(p*.21)*.39+noise(p*1.6)*.21+cement.r*.82;
            albedo=mix(albedo,vec3(.38,.215,.113)*sand*(1.-wetness*.49),verge);
            metal*=1.-verge;
            rough=mix(rough,.91-.42*wetness,verge);
        }
        occlusion=orm.r*(1.-.28*crack);
    } else if(m==6) {
        vec2 q=p*8.8;
        vec2 dist=abs(fract(q)-.5);
        float line=smoothstep(.433,.497,max(dist.x,dist.y));
        vec3 mold=texture(plaster,p*.47).rgb;
        albedo=tint*mix(.53,1.14,hash21(floor(q)))*(.52+mold*1.53);
        albedo=mix(albedo,vec3(.075,.069,.061),line);
        rough=.225+line*.43;
        nm=texture(concrete_n,p*.41).rgb;
        nm.xy=(nm.xy-.5)*.19+.5+(fract(q)-.5)*line*.33;
    } else if(m==7) {
        float stroke=texture(neon,p).r;
        float halo=textureLod(neon,p,3.2).r;
        float bloom=textureLod(neon,p,4.9).r;
        float soot=texture(plaster,p*vec2(7.,3.)).r;
        albedo=vec3(.042,.027,.024)*(.7+soot)+.28*tint*stroke;
        emit=lamps*tint*(stroke*4.85+halo*.82+.28*bloom)+vec3(.53)*stroke;
        rough=.24+.23*soot;
    } else if(m==8 || m==9) {
        vec3 image=m==8?texture(stalls,p).rgb:texture(paper,p).rgb;
        albedo=image;
        if (m==8) emit=image*arg*lamps;
        rough=.74;
    } else if(m==10) {
        vec3 grain=texture(plaster,p*vec2(.48,3.3)).rgb;
        float ring=sin(p.y*113.+grain.r*10.+sin(p.x*2.7+p.y*19.));
        albedo=tint*(grain*2.59+.37)*(.86+.14*ring);
        rough=.56;
        nm=texture(concrete_n,p*vec2(.51,1.31)).rgb;
        bump=.58;
    } else if(m==11) {
        albedo=tint*(.72+.61*texture(concrete,p*1.33).g);
        rough=.88;
    } else if(m==12||m==16) {
        albedo=tint*(.82+.73*texture(plaster,p*.88).g);
        rough=m==12?.22:.84;
    } else if(m==17) {
        float ink=texture(boards,p).r;
        vec3 old=texture(plaster,p*vec2(6,2)).rgb;
        albedo=mix(vec3(.94,.77,.55),vec3(.27,.023,.013),ink)*(.23+old*2.);
        emit=albedo*arg*lamps;
        rough=.45;
    } else {
        if(m==18 || m==28){
            // Each mid-distance wing reads a different group of bays.
            vec2 cell=p*vec2(.318,.333333);
            vec2 uv=(cell+vec2(floor(mod(arg*7.,6.)),floor(mod(arg*13.,5.))))/vec2(6.,5.33);
            vec3 wall=texture(tenements,uv).rgb;
            float lit=smoothstep(.10,.47,max(wall.r,wall.g)*.86-min(wall.r,wall.b)*.27);
            float variation=hash21(floor(cell)+arg);

            albedo=tint*(wall*1.39+.046);
            emit=wall*(.009+lit*(.175+variation*.68))*lamps*(1.-daylight*.88);
            rough=.82-.44*lit;
            nm=texture(concrete_n,p*.43).rgb;
            bump=.57;
        } else if(m==19){
            float rib=pow(.5+.5*cos(p.y*205.),5.);
            float fiber=texture(plaster,p*1.6).r;
            albedo=tint*(.63+fiber);
            emit=(tint*vec3(1.18,.64,.73)+vec3(.032,.004,.002))*arg*(.76-.34*rib)*lamps;
            rough=.63;
            nm.y+=sin(p.y*205.)*.134;
        } else if(m==20 || m==26){
            vec3 stain=texture(plaster,p*vec2(.6,.38)).rgb;
            vec3 ox=texture(zinc,p*.54).rgb;
            float band=step(.48,fract(p.x*(2.1+arg*.28)));
            float rust=smoothstep(.16,.31,ox.r-ox.g);
            if(m==20) {
                albedo=mix(tint,vec3(.77,.71,.58),band*.71*step(.1,arg))*(.36+stain*1.45);
                rough=.46-.16*wetness;
                nm=texture(concrete_n,p*.74).rgb;
                bump=.27;
            } else {
                float corrugation=sin(p.x*73.0);
                albedo=mix(tint*(.49+stain),ox*1.19,rust)*(.78+.18*corrugation);
                nm=texture(zinc_n,p*.54).rgb;
                nm.x+=corrugation*.23;
                metal=mix(.57,.18,rust);
                rough=.56-.21*wetness+.12*rust;
            }
        } else if(m==22){
            vec3 label=texture(inscriptions,p).rgb;
            float grit=texture(plaster,p*vec2(6.8,4.1)).g;
            albedo=label*(.64+grit*.93);
            emit=albedo*arg*lamps;
            rough=.43;
        } else if(m==23){
            float glaze=sin(87.*p.x+sin(311.*p.y)*1.6);
            float stripe=smoothstep(.28,.48,glaze+.6*cos(229.*p.y));
            albedo=mix(tint,vec3(.013,.05,.15),stripe*.53);
            rough=.25;
        } else if(m==24){
            // The contour and the cut-out between leaves are geometry.
            vec2 blade=clamp(p,vec2(0.),vec2(1.));
            float x=abs(blade.x-.5);
            float vein=1.-smoothstep(.003,.028,x);
            float ribs=pow(.5+.5*cos((blade.y-x*.29)*67.),10.)*(1.-smoothstep(.32,.5,x));
            float fleck=noise(blade*vec2(32.,47.));
            float edge=smoothstep(.33,.5,x);
            albedo=tint*(.66+.11*ribs+.18*fleck+.36*blade.y+.13*edge);
            albedo+=vec3(.071,.083,.016)*vein;
            rough=.49-.135*wetness+.08*fleck;
            nm.xy+=vec2((.5-blade.x)*.17,.034*ribs);
            occlusion=.66+.34*smoothstep(0.,.53,blade.y);
        } else if(m==27){
            float seam=fract(p.y*3.145);
            float ribs=.5+.5*cos(6.283185*seam);
            float wash=texture(plaster,p*vec2(1.38,.29)).g;
            vec3 dirt=texture(zinc,p*.69).rgb;
            float oxidation=smoothstep(.102,.31,dirt.r-dirt.g)*.62;
            albedo=mix(tint*(.64+.67*wash),dirt*1.28,oxidation);
            rough=.23+.19*wash+.24*oxidation;
            metal=.82-.45*oxidation;
            nm=texture(zinc_n,p*vec2(.45,1.47)).rgb;
            nm.y+=.14*(ribs-.5);
            bump=.54;
        } else if(m==25){
            float fleck=texture(zinc,p*.68).g;
            float soot=texture(plaster,p*.31).r;
            albedo=tint*(.83+soot*.44);
            albedo=mix(albedo,vec3(.16,.073,.04),smoothstep(.18,.35,fleck-soot)*.84);
            metal=.19;
            rough=.21+fleck*.22;
            nm=texture(zinc_n,p*.42).rgb;
            bump=.18;
        } else {
            vec2 thread=fract(p*vec2(56.,44.));
            float crossweave=step(.45,thread.x)*step(.21,thread.y);
            vec3 wear=texture(plaster,p*1.37).rgb;
            float pattern=step(.72,fract(p.y*12.))*step(.36,arg);
            albedo=tint*(.74+wear*.79+.08*crossweave)*(1.-pattern*.26);
            rough=.86;
            nm=texture(concrete_n,p*.62).rgb;
            bump=.19;
        }
    }

    // Photo-scanned finish layers. Texture coordinates on the buildings are metres.
    // Combine slopes in tangent space; leave the existing room probes and lights intact.
    if(m==30 || m==0 || m==15) {
        vec2 wall_uv=p*.263+vec2(.18,.31);
        vec2 crack_uv=p*.48;
        vec3 mineral=texture(ph_damp_color,wall_uv).rgb;
        vec3 cracked=texture(ph_render_color,crack_uv).rgb;
        vec3 lime_arm=texture(ph_damp_arm,wall_uv).rgb;
        vec3 crack_arm=texture(ph_render_arm,crack_uv).rgb;
        float broken=smoothstep(.32,.68,noise(p*.78)+.17*noise(p*3.7)-.08);
        float mix_crack=m==15?.18:.24+.62*broken;
        vec3 arm=mix(lime_arm,crack_arm,mix_crack);
        float stains=1.-smoothstep(.035,.20,mineral.g);
        vec3 finish=mix(mineral*vec3(3.91,4.47,4.85),cracked*vec3(3.97,5.56,7.56),mix_crack);
        albedo*=clamp(.32+.71*finish,vec3(.24),vec3(1.32))*(1.-.21*stains);
        vec2 lime=texture(ph_damp_normal,wall_uv).rg-.5;
        vec2 cracks=texture(ph_render_normal,crack_uv).rg-.5;
        vec2 grain=texture(concrete_n,p*.84).rg-.5;
        vec2 slope=lime*(1.18-.48*mix_crack)+cracks*mix_crack*1.55+grain*(m==15?1.12:.55);
        nm.xy=.5+clamp(slope,vec2(-.43),vec2(.43));
        bump=m==15?1.62:1.48;
        rough=clamp(arm.g-.08*broken-wetness*(.145+.21*stains),.35,.96);
        occlusion*=arm.r;
    } else if(m==35 || m==6) {
        vec2 tile_uv=p*vec2(.305,.305);
        vec3 glaze=texture(ph_ceramic_color,tile_uv).rgb;
        vec3 arm=texture(ph_ceramic_arm,tile_uv).rgb;
        vec2 bevel=texture(ph_ceramic_normal,tile_uv).rg-.5;
        float mortar=1.-smoothstep(.47,.87,arm.r);
        if(m==35){
            albedo=tint*clamp(glaze*vec3(8.6,9.6,10.5),vec3(.20),vec3(1.46));
            albedo*=.65+.55*texture(plaster,p*vec2(.67,.15)).r;
            nm.xy=.5+bevel+.28*(texture(concrete_n,p*.62).rg-.5);
            rough=.19+.28*arm.g+.35*mortar-.1*wetness;
            bump=1.24;
            occlusion=arm.r;
        } else {
            vec2 edge=fract(p*8.8)-.5;
            vec2 lip=smoothstep(vec2(.408),vec2(.461),abs(edge))*(1.-smoothstep(vec2(.461),vec2(.49),abs(edge)));
            nm.xy=.5+.19*sign(edge)*lip+.24*(texture(concrete_n,p*1.15).rg-.5);
            rough=clamp(rough+.13*arm.g,.21,.86);
            bump=1.15;
        }
    } else if(m==1 || m==31 || m==25 || m==27){
        // Building mesh batches share world coordinates. Project the same metric
        // patch through adjoining rails, returns, pipe seams and end caps.
        mat3 to_world=mat3(INV_VIEW_MATRIX);
        vec3 wp=(INV_VIEW_MATRIX*vec4(VERTEX,1.)).xyz;
        vec3 normal_ws=normalize(to_world*NORMAL);
        vec3 blend=abs(normal_ws);
        blend*=blend;
        blend*=blend;
        blend/=max(dot(blend,vec3(1.)),.0001);
        vec3 q=wp*.87+vec3(.37,.28,.61);
        vec2 side=vec2(q.z,-q.y), top=q.xz, front=vec2(q.x,-q.y);
        vec3 paint=texture(ph_oxide_color,side).rgb*blend.x
                  +texture(ph_oxide_color,top).rgb*blend.y
                  +texture(ph_oxide_color,front).rgb*blend.z;
        vec3 arm=texture(ph_oxide_arm,side).rgb*blend.x
                +texture(ph_oxide_arm,top).rgb*blend.y
                +texture(ph_oxide_arm,front).rgb*blend.z;
        // Reorient each OpenGL normal's slopes before blending. The flat part
        // contributes no tilt, including where a pipe turns through 45 degrees.
        vec2 sx=texture(ph_oxide_normal,side).xy-.5;
        vec2 sy=texture(ph_oxide_normal,top).xy-.5;
        vec2 sz=texture(ph_oxide_normal,front).xy-.5;
        vec3 slope=vec3(0.,sx.y,sx.x)*blend.x
                  +vec3(sy.x,0.,-sy.y)*blend.y
                  +vec3(sz.x,sz.y,0.)*blend.z;
        nm.xy=.5+vec2(dot(slope,to_world*TANGENT),dot(slope,to_world*BINORMAL));
        float decay=smoothstep(.26,.84,noise(wp.xz*1.8+wp.y*.36));
        float chip=smoothstep(.18,.43,paint.r-paint.b)*(.035+.44*decay);
        float grain=clamp(.72+.54*paint.g+.15*arm.r,.55,1.23);
        albedo=mix(tint*grain,paint*vec3(.44,.32,.27),chip);
        bump=.85;
        rough=clamp(.21+arm.g*.44+chip*.34-wetness*.12,.22,.91);
        metal=mix(m==27?.76:.23,.035,chip);
        if(m==27 && abs(normal_ws.y)<.5){
            // The rolled seams stay horizontal around the whole tank.
            nm.y+=.11*cos(6.283185*wp.y*3.145);
        }
        occlusion=arm.r;
    } else if(m==2 || m==26) {
        // Only real sheet cladding gets flutes. The mesh U runs across the
        // sheet and V down its slope. Keep the scan square (~9 cm rib pitch).
        vec2 uv=p/5.5;
        vec3 tin=texture(ph_iron_color,uv).rgb;
        vec3 arm=texture(ph_iron_arm,uv).rgb;
        float rust=smoothstep(.042,.18,tin.r-tin.g)*smoothstep(.25,.76,noise(p*2.6));
        albedo=mix(tint*(.58+tin.r*3.7),tin*1.36,rust*.71);
        nm=texture(ph_iron_normal,uv).rgb;
        bump=1.29;
        rough=clamp(arm.g*.64+rust*.19-.21*wetness,.21,.96);
        metal=mix(.61,.045,rust);
        occlusion=arm.r;
    } else if(m==32){
        // Swung-out panes are separate geometry with a fixed atlas rectangle.
        vec2 pane=clamp((p-vec2(.769,.76))/vec2(.18,.208),vec2(0.),vec2(1.));
        vec2 inset=min(pane,1.-pane);
        float border=1.-smoothstep(.0,.116,min(inset.x,inset.y*2.));
        float dust=1.-smoothstep(.08,.27,texture(plaster,pane*vec2(1.7,.66)).r);
        float layer=dust*(.032+.096*border);
        albedo=mix(albedo,vec3(.21,.18,.128),layer);
        rough+=layer*.72;
    } else if(m==10){
        vec2 uv=p*vec2(.57,.79);
        vec3 finish=texture(ph_wood_color,uv).rgb;
        vec3 arm=texture(ph_wood_arm,uv).rgb;
        albedo=tint*clamp(.52+finish.g*7.2,.34,1.53);
        nm=texture(ph_wood_normal,uv).rgb;
        rough=clamp(arm.g*.81-wetness*.15,.22,.87);
        bump=1.42;
        occlusion=arm.r;
    }
    // RT traces indirect illumination and ignores the material AO output.
    // Keep only a small amount of the sub-metre cavity contrast in that path.
    float access=mix(1.,clamp(COLOR.a,.28,1.),contact_ao);
    ALBEDO=albedo*mix(1.,access,traced_contact);
    METALLIC=metal;
    ROUGHNESS=rough;
    AO=mix(1.,occlusion*access,contact_ao);
    AO_LIGHT_AFFECT=.26*contact_ao;
    NORMAL_MAP=nm;
    NORMAL_MAP_DEPTH=bump;
    EMISSION=emit;
}
