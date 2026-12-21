shader_type spatial;
render_mode diffuse_burley, specular_schlick_ggx;

// Each row is a cubemap in +X,-X,+Y,-Y,+Z,-Z order followed by two
// transparent cutouts. The RT custom hit shader binds 2D textures only.
uniform sampler2D probes : source_color, filter_linear_mipmap, repeat_disable;
uniform sampler2D shop_probes : source_color, filter_linear_mipmap, repeat_disable;
uniform sampler2D windows : source_color, filter_linear_mipmap, repeat_disable;
uniform sampler2D plaster : source_color, filter_linear_mipmap, repeat_enable;
uniform sampler2D concrete : source_color, filter_linear_mipmap, repeat_enable;
uniform sampler2D concrete_n : hint_normal, filter_linear_mipmap, repeat_enable;
uniform float wetness = 1.0;
uniform float daylight = 0.0;
uniform float lamps = 1.0;
uniform float contact_ao = 1.0;
uniform float traced_contact = 0.0;
uniform float dirt_opacity : hint_range(0., .35) = .16;

const vec3 ROOM = vec3(3.8,2.85,3.55);
const vec3 PROBE = vec3(0.,0.,1.48);

// Overscanned faces have 32 guard texels on all sides. Explicit, bounded
// mip levels work for camera rays, reflected rays and across face seams.
vec4 tile(float row, float face, vec2 st, float lod){
    vec2 uv = (vec2(face,mod(row,8.))+.5+st*vec2(.46875,-.46875))*.125;
    float level=clamp(lod,0.,5.);
    if(row>=8.)return textureLod(shop_probes,uv,level);
    return textureLod(probes,uv,level);
}

vec3 sample_room(float row, vec3 dir, float lod){
    vec3 a=abs(dir);
    float face;
    vec2 st;
    if(a.x>=max(a.y,a.z)){
        face=dir.x>0.?0.:1.;
        st=vec2(-dir.z*sign(dir.x),dir.y)/a.x;
    }else if(a.y>=a.z){
        face=dir.y>0.?2.:3.;
        st=vec2(dir.x,-dir.z*sign(dir.y))/a.y;
    }else{
        face=dir.z>0.?4.:5.;
        st=vec2(dir.x*sign(dir.z),dir.y)/a.z;
    }
    return tile(row,face,st,lod).rgb;
}

vec3 layer_at(vec3 base,vec3 origin,vec3 ray,float exit_t,float depth,
              float row,float layer,vec2 scale,float lod,float strength){
    float t=depth/ray.z;
    vec2 st=(origin.xy+ray.xy*t)*2./ROOM.xy*scale;
    if(t<exit_t && max(abs(st.x),abs(st.y))<1.){
        vec4 item=tile(row,layer,st,lod);
        base=mix(base,item.rgb*strength,item.a);
    }
    return base;
}

void fragment(){
    // X points along the sill, Y upwards and Z into the flat. Project the
    // actual incoming ray (also for reflected views), not a fixed camera yaw.
    vec3 up=normalize(cross(NORMAL,TANGENT));
    float facing=clamp(dot(VIEW,NORMAL),.001,1.);
    vec3 ray=vec3(-dot(VIEW,TANGENT),-dot(VIEW,up),facing);
    vec2 extent=max(COLOR.rg*vec2(8.,4.),vec2(.15));
    float seed=round(COLOR.b*255.);
    vec2 pane=clamp((fract(UV*4.)-.008)/.984,vec2(0.),vec2(1.));
    float id=dot(floor(UV*4.),vec2(1.,4.));
    float energy=UV2.y;
    // Kit::panel encodes the shop type directly. Preserve the orientation
    // of signs, menus and labels when looking through opposite facades.
    int material=int(UV2.x+.5);
    bool transom=material==45;
    bool stockroom=material==46;
    bool retail=material==21 || transom || stockroom;
    float steel=step(30.,UV2.x);
    float cold=step(8.,id);
    float dark=step(12.,id);
    float row=retail?8.+id:mod(id+floor(seed*.25),8.);
    float shade=fract(seed*.381966);
    float flip=(!retail && seed>127.)?-1.:1.;
    vec3 size=vec3(max(3.19+.84*shade,extent.x+.41),
                   max(2.85,extent.y+.43),2.65+.92*fract(seed*.277));
    vec3 origin=vec3((pane.x-.5)*extent.x,(.5-pane.y)*extent.y+.116,0.);
    if(retail){
        size=vec3(max(3.8,extent.x+.31),max(2.85,extent.y+.19),stockroom?1.88:3.07);
        origin.y=(.5-pane.y)*extent.y+(transom?.99:(stockroom?0.:-.02));
    }
    origin.x*=flip;
    ray.x*=flip;
    // Convert to the proportions of the baked room. Starting on the front
    // plane and inside both jambs means only the far slab intersections matter.
    origin*=ROOM/size;
    ray*=ROOM/size;
    vec3 half_box=ROOM*.5;
    vec3 dist=vec3(half_box.xy-sign(ray.xy)*origin.xy,ROOM.z);
    vec3 far_t=dist/max(abs(ray),vec3(.00001));
    float exit_t=min(far_t.x,min(far_t.y,far_t.z));
    vec3 hit=origin+ray*exit_t;
    float px=2.*length(VERTEX)/max(1.,VIEWPORT_SIZE.y*abs(PROJECTION_MATRIX[1][1]));
    float footprint=px/max(facing,.15);
    float mip=log2(max(.01,footprint*250.));
    float height_px=min(extent.x,extent.y)/max(.0001,px);
    float near_weight=retail?1.:smoothstep(8.,28.,height_px);

    // Rain beads, dust and wiping marks are anchored to the sheet of glass.
    vec2 uv=pane*extent+vec2(seed*.031,seed*.111);
    float dust=texture(plaster,uv*.78).g;
    float streak=texture(concrete,uv*vec2(4.76,.61)).r;
    vec2 drops=texture(concrete_n,uv*vec2(3.73,.69)).rg-.5;
    vec2 speck=texture(concrete_n,uv*1.04).rg-.5;
    float film=clamp(.35*dust+.25*streak+wetness*length(drops)*.53,.0,.46);
    float grain=clamp(.26+film*1.6+.48*speck.x,.0,1.);
    vec2 inside=min(pane,1.-pane)*extent;
    float edge=min(inside.x,inside.y);
    float bars=abs(pane.y-.19)*extent.y;
    float columns=mix(4.,clamp(floor(extent.x/.57),2.,6.),steel);
    float bead=abs(fract(pane.x*columns+.5)-.5)*extent.x/columns;
    float aa=clamp(footprint*.51,.001,.028);
    // The shopfront mullions and shutter slats are already modelled.
    float rail=retail?edge-.02:min(min(bars,bead),edge-.017);
    float clear_glass=smoothstep(.007-aa,.019+aa,rail);
    float border=1.-smoothstep(.012,.098,rail);
    float grime=clamp(.15*border+film+.11*grain,.0,.57);
    // A thin surface layer in pane metres, independent of the parallax ray.
    // Residue gathers below the frames, with sparse streaks across the glass.
    vec2 spot_uv=uv+vec2(.27,.69);
    float patches=texture(plaster,spot_uv*vec2(.93,.62)).g;
    float runoff=texture(plaster,spot_uv*vec2(5.6,.78)).r;
    float residue=1.-smoothstep(.065,.27,patches);
    float trails=1.-smoothstep(.052,.155,runoff);
    float sill=1.-smoothstep(.015,.235,(1.-pane.y)*extent.y);
    float fringe=1.-smoothstep(.015,.115,rail);
    float flecks=smoothstep(.07,.19,length(speck));
    float mask=clamp(residue*(.11+.76*trails+.42*fringe)
                    +(.15+.65*trails)*max(sill,fringe)
                    +flecks*(.32+.51*residue)+.13*trails,0.,1.);
    float deposit=dirt_opacity*mask*clear_glass*smoothstep(8.,42.,height_px);
    float rim=smoothstep(.002-aa,.009+aa,rail)*(1.-clear_glass);
    vec3 metal=mix(vec3(.048,.048,.04),vec3(.113,.148,.133),steel);
    vec3 glow=vec3(0.);
    if(near_weight>0.){
        vec2 warp=(speck*.005+drops*.014*wetness)*near_weight*(retail?.5:1.);
        vec3 room=sample_room(row,hit-PROBE+vec3(warp,0.),mip+film);
        vec3 offset=origin+vec3(warp*.41,0.);
        vec3 tint;
        if(retail){
            // Open stalls have physical counters in front of the back glass.
            if(!stockroom){
                room=layer_at(room,offset,ray,exit_t,1.036,row,6.,vec2(1.),mip,1.29);
                room=layer_at(room,offset,ray,exit_t,.30,row,7.,vec2(1.),mip,1.23);
            }
            tint=(id==3. || id==6.)?vec3(.84,.98,1.05):vec3(1.,.90,.77);
            vec3 indoor=tint*(room+.006)*energy*1.16*lamps;
            glow=mix(indoor,indoor*.4+room*vec3(.27,.29,.31),daylight);
        }else{
            room=layer_at(room,offset,ray,exit_t,.78,row,6.,vec2(1.),mip,1.46);
            float draw=mix(.58,1.08,fract(seed*.147));
            room=layer_at(room,offset,ray,exit_t,.193,mod(row+mod(seed,4.),8.),7.,vec2(draw,1.),mip,2.1);
            // Preserve the apartment's tungsten, fluorescent or unlit state.
            tint=mix(vec3(1.06,.67,.35),vec3(.49,1.03,1.18),cold);
            tint=mix(tint,vec3(.29,.59,.86),dark);
            float luminous=mix(energy*(.94+.23*shade),.047+.048*shade,dark);
            float luma=dot(room,vec3(.24,.67,.09));
            room=mix(room,vec3(luma),.12+.33*dark);
            vec3 indoor=tint*(room+.017)*luminous*lamps*mix(.72,1.,dark);
            vec3 sky_fill=room*mix(vec3(.56,.61,.64),vec3(.27,.398,.49),dark);
            glow=mix(indoor,indoor*.124+sky_fill*.34,daylight);
        }
        glow*=mix(.027,1.,clear_glass)*(.77+.23*smoothstep(0.,.158,edge));
        glow*=1.-.19*border+.27*(.5-grain);
        glow+=rim*(.023+.044*min(energy,1.)*(1.-dark))*tint;
    }
    if(near_weight<1.){
        vec3 far_room=textureLod(windows,UV,clamp(log2(512./max(1.,height_px)),0.,5.)).rgb;
        glow=mix(far_room*(energy*lamps*(1.-.863*daylight)+.055),glow,near_weight);
    }
    float access=mix(1.,clamp(COLOR.a,.28,1.),contact_ao);
    float transmission=(1.-grime)*(1.-.79*pow(1.-facing,4.));
    vec3 glass=vec3(.048,.069,.081)*(.53+1.77*grime);
    // Composite over the room here to retain the opaque depth and RT hit.
    glass=mix(glass,vec3(.245,.205,.145)*(.7+.6*grain),deposit);
    ALBEDO=mix(metal*(.52+grain+rim),glass,clear_glass)*mix(1.,access,traced_contact);
    // Translucent deposits scatter a little of the adjacent indoor light.
    vec3 transmitted=glow*transmission;
    float spill=min(.36,dot(transmitted,vec3(.22,.69,.09))*.23);
    EMISSION=mix(transmitted,vec3(1.,.86,.68)*spill,deposit);
    METALLIC=mix(.55,.17,clear_glass);
    SPECULAR=retail?.36:.46;
    ROUGHNESS=.142+.39*grime+.072*(1.-wetness)+.63*deposit;
    NORMAL_MAP=vec3(.5+drops*(.047+.12*wetness)+speck*.047,1.);
    AO=access;
    AO_LIGHT_AFFECT=.26*contact_ao;
}

