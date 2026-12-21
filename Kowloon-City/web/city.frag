precision highp sampler2DArray;
precision highp sampler3D;
precision highp usampler3D;
in vec3 P,N;
in vec2 U;
in vec4 C;
flat in int M;
flat in float power;
layout(location=0) out vec4 frag;
layout(location=1) out vec4 materialInfo;
uniform sampler3D probes,occupancy;
uniform sampler2DArray maps,prints,scans;
uniform float highRes;
uniform sampler2D home,shop,prop,nearDepth,farDepth,mirrorTex,emitters,skyMap;
uniform sampler3D volume;
uniform usampler3D bins;
uniform vec3 sun,eye,forward;
uniform mat4 nearMat,farMat,mirrorMat;
uniform float clock,day,rain,reflection,torch,quality,shadowOn,mirroring;
float hash(vec2 p){vec3 a=fract(vec3(p.xyx)*vec3(.1031,.11369,.13787));a+=dot(a,a.yzx+19.19);return fract((a.x+a.y)*a.z);}
float noise(vec2 p){
 vec2 f=fract(p),i=floor(p);
 f=f*f*(3.-2.*f);
 return mix(mix(hash(i),hash(i+vec2(1,0)),f.x),mix(hash(i+vec2(0,1)),hash(i+1.),f.x),f.y);
}
vec2 octNormal(vec3 n) {
 n/=abs(n.x)+abs(n.y)+abs(n.z);
 vec2 enc=n.z<0.?(1.-abs(n.yx))*mix(vec2(-1.),vec2(1.),step(0.,n.xy)):n.xy;
 return enc*.5+.5;
}
vec3 blockUV(vec3 p){return (p+vec3(64,2,36))/vec3(128,40,72);}
float inside(vec3 uv){
 vec3 margin=min(uv,1.-uv)*vec3(128.,40.,72.);
 return smoothstep(0.,2.,min(margin.x,min(margin.y,margin.z)));
}
vec4 radiance(vec3 p){
 vec3 uv=blockUV(p);
 vec4 t=textureLod(probes,uv,0.);
 return mix(vec4(0.,0.,0.,1.),vec4(4.*t.rgb*t.rgb,t.a),inside(uv));
}
// Trace a short secondary ray for off-screen reflections. A hit returns
// either emissive radiance or a diffuse wall lit from its outward side.
vec3 localProbe(vec3 p,vec3 dir,vec3 fallback,float rough){
 vec3 uv=blockUV(p);
 if(quality<12.||mirroring>.5||inside(uv)<.5)return fallback;
 vec3 stepDir=dir/vec3(128.,40.,72.);
 float stepSize=.45;
 for(int j=0;j<17;j++){
   uv+=stepDir*stepSize;
   stepSize*=1.076;
   vec4 cell=textureLod(occupancy,uv,0.);
   if(cell.a>0.){
     vec4 source=textureLod(probes,uv-stepDir*.65,0.);
     vec3 light=4.*source.rgb*source.rgb;
     vec3 wall=cell.rgb*cell.rgb*(.48*light+fallback*(.11+.81*source.a));
     vec3 energy=cell.a>.5?4.*cell.rgb*cell.rgb*mix(.84,.22,day):wall;
     return mix(fallback,energy,inside(uv)*(.84-.52*rough));
   }
 }
 return fallback;
}
vec3 sq(vec3 a){return a*a;}
vec3 mapC(int i,vec2 p){
 int layer=i%10;
 vec3 texel=vec3(0.);
 if(highRes>.5&&(layer<3||layer==6)){
   int index=(layer==6?3:layer)+(i>=10?4:0);
   texel=texture(scans,vec3(p,index)).rgb;
 }else texel=texture(maps,vec3(p,i)).rgb;
 return texel;
}
vec3 printC(int i,vec2 p){return sq(texture(prints,vec3(p,i)).rgb);}
vec4 roomTile(float row,float face,vec2 st,float lod){
 vec2 uv=(vec2(face,mod(row,8.))+.5+st*vec2(.46875,-.46875))*.125;
 vec4 t=row>=8.?textureLod(shop,uv,lod):textureLod(home,uv,lod);
 return vec4(sq(t.rgb),t.a);
}
vec3 roomColor(vec3 n,vec3 v,float d,out float frame,out vec3 residue){
 vec2 tex=U*4.,pane=clamp((fract(tex)-.008)/.984,0.,1.);
 float id=dot(floor(tex),vec2(1.,4.)),seed=round(C.b*255.);
 bool retail=M==85||M>=109;
 float row=retail?id+8.:mod(id+floor(seed*.25),8.);
 vec2 ext=max(C.rg*vec2(8,4),vec2(.16));
 float flip=!retail&&seed>127.?-1.:1.;
 vec3 tangent=normalize(cross(vec3(0,1,0),n));
 vec3 ray=vec3(-dot(v,tangent)*flip,-v.y,max(.01,dot(v,n)));
 vec3 o=vec3((pane-.5)*ext*vec2(flip,-1)+vec2(0,M==109?.99:retail?-.02:.116),0);
 vec3 unit=vec3(3.8,2.85,3.55);
 vec3 room=vec3(3.19+.84*fract(seed*.381966),2.85,2.65+.92*fract(seed*.277));
 if(retail)room=vec3(3.8,2.85,M==110?1.88:3.07);
 vec3 scale=unit/vec3(max(room.xy,ext+vec2(.36,.28)),room.z);
 vec2 local=pane*ext+vec2(.031,.111)*seed;
 vec2 speck=mapC(19,local*1.04).rg-.5;
 vec2 drops=mapC(19,local*vec2(3.73,.69)).rg-.5;
 vec2 warp=(speck*.009+drops*.028*rain)*(1.-smoothstep(8.,28.,d));
 ray*=scale;o*=scale;
 vec3 farT=(vec3(unit.xy*.5-sign(ray.xy)*o.xy,unit.z))/max(abs(ray),vec3(.001));
 float exitT=min(farT.x,min(farT.y,farT.z));
 vec3 r=o+ray*exitT+vec3(warp,-1.48),a=abs(r);
 vec2 delta=max(abs(dFdx(U)),abs(dFdy(U)))*4.*ext;
 float pixel=max(delta.x,delta.y);
 float lod=clamp(log2(max(.005,pixel*149.)),0.,4.);
 vec3 base;
 if(a.x>=max(a.y,a.z))base=roomTile(row,r.x>0.?0.:1.,vec2(-r.z*sign(r.x),r.y)/a.x,lod).rgb;
 else if(a.y>=a.z)base=roomTile(row,r.y>0.?2.:3.,vec2(r.x,-r.z*sign(r.y))/a.y,lod).rgb;
 else base=roomTile(row,r.z>0.?4.:5.,vec2(r.x*sign(r.z),r.y)/a.z,lod).rgb;
 for(int i=0;i<2;i++){
   float t=(i==0?(retail?1.036:.78):(retail?.30:.193))/ray.z;
   vec2 st=2.*(o.xy+warp*.4+t*ray.xy)/unit.xy;
   float atlas=row;
   if(!retail&&i==1){atlas=mod(row+mod(seed,4.),8.);st.x*=.58+.5*fract(seed*.147);}
   if(t<exitT&&max(abs(st.x),abs(st.y))<1.&&M!=110){
     vec4 layer=roomTile(atlas,6.+float(i),st,lod);
     base=mix(base,layer.rgb*(retail?1.25:(i==0?1.46:2.1)),layer.a);
   }
 }
 vec2 edge=min(1.-pane,pane)*ext;
 float cols=M==96?clamp(floor(ext.x/.57),2.,6.):4.;
 float bar=abs(fract(pane.x*cols+.5)-.5)*ext.x/cols;
 float rail=min(edge.x,edge.y);
 rail=retail?rail-.02:min(rail-.017,min(bar,abs(pane.y-.19)*ext.y));
 float aa=clamp(.51*pixel,.001,.028);
 frame=1.-smoothstep(.007-aa,.019+aa,rail);
 float dirt=1.-smoothstep(.29,.56,mapC(0,local*vec2(.93,.62)).g);
 float trace=1.-smoothstep(.29,.5,mapC(1,local*vec2(5.6,.78)).r);
 float fringe=1.-smoothstep(.015,.112,rail);
 float sill=1.-smoothstep(.016,.23,(1.-pane.y)*ext.y);
 float film=.16*clamp(dirt*(.11+.65*trace+.4*fringe)+(.15+.64*trace)*max(sill,fringe)+smoothstep(.07,.23,length(speck))*.54,0.,1.);
 residue=vec3(drops*rain*.18+speck*.065,film+.13*fringe);
 vec3 indoor=retail?vec3(1.,.885,.71):id<8.?vec3(1.04,.602,.3):id<12.?vec3(.48,.96,1.13):vec3(.24,.52,.85);
 float strength=(!retail&&id>=12.)?.064:power;
 float transmission=(1.-.76*pow(1.-max(0.,dot(v,n)),4.))*(.96-film-.16*fringe);
 vec3 glow=(base+.011)*indoor*strength*(retail?1.14:1.42);
 glow=mix(glow,glow*(retail?.48:.12)+base*vec3(.19,.23,.268),day);
 return (glow*transmission+film*min(vec3(.32),glow))*(1.-frame);
}
float shade(sampler2D dep,vec3 q,float bias){
 vec2 t=1./vec2(textureSize(dep,0));
 float lit=0.,total=0.;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
    vec2 o=vec2(i,j),uv=q.xy+o*t;
    float w=(2.-abs(o.x))*(2.-abs(o.y));
    float dz=textureLod(dep,uv,0.).r-q.z;
    lit+=w*smoothstep(-bias*1.12,-bias*.35,dz);
    total+=w;
 }
 return lit/total;
}
float shadow(vec3 n){
 if(shadowOn<.5)return 1.;
 vec3 q=(nearMat*vec4(P+n*.018,1)).xyz*.5+.5;
 float edge=max(abs(q.x-.5),abs(q.y-.5));
 float bias=.000109+.00032*(1.-max(dot(n,sun),0.));
 if(edge<.46)return shade(nearDepth,q,bias);
 vec3 w=(farMat*vec4(P+n*.063,1)).xyz*.5+.5;
 float l=max(abs(w.x-.5),abs(w.y-.5))>.496?1.:shade(farDepth,w,bias*2.);
 if(edge<.49)l=mix(shade(nearDepth,q,bias),l,smoothstep(.46,.49,edge));
 return l;
}
vec3 brdf(vec3 n,vec3 v,vec3 l,vec3 base,float rough,float metal){
 float nl=max(dot(n,l),0.),nv=max(dot(n,v),.015);
 vec3 h=normalize(v+l);
 float a=max(.023,rough*rough),a2=a*a,nh=clamp(dot(h,n),0.,1.);
 float den=nh*nh*(a2-1.)+1.;
 float gv=nl*sqrt(nv*nv*(1.-a2)+a2);
 float gl=nv*sqrt(nl*nl*(1.-a2)+a2);
 float spec=a2*.5/(max(gv+gl,.0001)*den*den);
 vec3 f0=mix(vec3(.04),base,metal);
 vec3 F=mix(f0,vec3(1.),pow(1.-clamp(dot(h,v),0.,1.),5.));
 return nl*((1.-F)*(1.-metal)*base+min(spec,25.)*F);
}
vec3 indirect(vec3 point){
 return texture(volume,clamp((point+vec3(96.5,4.5,64.5))/vec3(192.,48.,160.),0.,1.)).rgb;
}
void main(){
 int m=M;vec2 p=U;
 if(mirroring>.5&&P.y<.071)discard;
 vec3 n=normalize(N),v=normalize(eye-P);
 if(dot(n,v)<0.)n=-n;
 float d=length(eye-P);
 vec3 base=pow(max(C.rgb,vec3(0)),vec3(2.2)),glow=vec3(0.);
 float ao=C.a,rough=.69,metal=0.,wet=0.,bump=.0;
 vec2 uv=p,extraSlope=vec2(0.);
 int layer=9;
 vec3 dx=dFdx(P),dy=dFdy(P);
 if(m==52){
   vec4 tex=texture(prop,p);
   if(tex.a<.35)discard;
   base=pow(tex.rgb,vec3(2.24));ao=.78;
 }else if(m>=64){
   float f;vec3 dirt;glow=roomColor(n,v,d,f,dirt);
   vec3 glass=mix(vec3(.026,.054,.063),vec3(.216,.174,.143),dirt.z);
   base=mix(glass,vec3(.048,.059,.053),f);
   metal=mix(.21,.5,f);rough=.128+.61*dirt.z+.44*f+.065*(1.-rain);
   vec3 right=cross(vec3(0.,1.,0.),n);
   n=normalize(n+right*dirt.x+vec3(0,dirt.y,0));
 }else if(m==51){
   vec4 spr=texture(prints,vec3(p,6.));
   if(spr.a<.42)discard;
   base*=sq(spr.rgb)*1.3;glow=base*.13;
 }else if(m==4){glow=pow(base,vec3(.73))*power*3.15;rough=.18;}
 else if(m==7){
   float stroke=texture(prints,vec3(p,0)).r;
   float halo=textureLod(prints,vec3(p,0),3.2).r;
   float penumbra=textureLod(prints,vec3(p,0),4.65).r;
   float soot=mapC(0,p*vec2(7.,3.)).r;
   glow=base*(18.6*stroke+1.58*halo+.38*penumbra)+vec3(1.28*stroke*stroke);
   base=vec3(.031,.018,.016)*(.39+soot)+.22*base*stroke;
   rough=.24+.23*soot;
 }else if(m==17){
   vec2 board=P.xy+P.z*.34;
   float dirt=mapC(1,board*.64).g;
   vec3 paint=mix(vec3(.9,.72,.49),vec3(.23,.012,.005),smoothstep(.085,.88,texture(prints,vec3(p,1)).r));
   base=paint*clamp(.26+sq(mapC(0,board*.62)).g*1.42+dirt*.47,.39,1.27);
   glow=base*power*.83;rough=.455;
 }else if(m==8||m==9||m==22){
   base=printC(m==8?2:m==9?3:4,p);
   if(m!=9)glow=base*power;
 }else if(m==18||m==28){
   vec3 wall=printC(5,(p*vec2(.318,.333)+floor(mod(power*vec2(7.,13.),vec2(6.,5.))))/vec2(6.,5.33));
   base*=wall*1.44+.05;glow=wall*max(wall.r-wall.b,0.)*(1.-day);
 }else if(m==5||m==13||m==43||m==40||m==33){
   layer=6;uv=p*(m==13?.339:.233);
   if(m==40)uv=P.xz*.29;
   vec3 rock=mapC(6,uv);
   vec3 cement=mapC(9,p*.487);
   vec2 tile=p*vec2(1.57,2.34);
   tile.x+=step(.5,fract(tile.y*.5))*.5;
   vec2 edge=fract(tile+(rock.r-.32)*.037+noise(p*11.)*.016)-.5;
   float seam=max(abs(edge.x),abs(edge.y));
   float gap=m==13?smoothstep(.477,.498,seam):0.;
   float lip=m==13?smoothstep(.449,.479,seam)*(1.-gap):0.;
   if(m==40&&power>.5&&power<2.5)gap=.36*(1.-smoothstep(0.,.035,abs(fract(p.y*.64)-.51)));
   if(m==40&&power==3.&&((abs(p.x-.5)<.01&&fract(p.y*.168)>.56)||abs(p.x-.5)>.47))base=vec3(.95,.82,.59);
   float level=hash(floor(tile));
   float trough=noise(p*.71)*.38+noise(p*vec2(2.7,1.4))*.27+noise(p*9.8)*.09+mapC(16,uv).b*.155+.105*level;
   float pool=smoothstep(.34,.54,trough);
   wet=rain*(1.-.76*gap)*(.37+.63*pool);
   if(m==13||m==5){
     base*=mix(sq(rock),sq(cement),m==13?.45:.05)*mix(1.95,.72,wet)*(1.-.65*gap)*mix(.83,1.23,level);
     n=normalize(n+vec3(edge.x,0.,edge.y)*lip*.13);
   }else base*=mix(.98,.34,wet*(m==40?.42:1.))*(.27+rock*1.32)*(1.-gap*.7);
   rough=mix(.64,.132,wet)+gap*.2;metal=.031+.11*wet;
   bump=mix(.94,.14,wet);ao*=1.-.28*gap;
 }else if(m==0||m==15||m==30||m==35||m==6||m==39){
   layer=(m==6||m==35)?4:(m==15?1:0);
   uv=p*(layer==4?.42:.257);
   vec3 wall=sq(mapC(layer,uv));
   float runs=mapC(0,p*vec2(.54,.086)).g;
   float cracks=mapC(1,p*.54).g;
   base*=clamp(wall*(layer==4?6.:3.3)+.12,.13,1.5)*(.33+runs*.89+cracks*.39);
   if(layer==4){
     vec2 j=fract(p*8.8)-.5;
     float seam=smoothstep(.443,.494,max(abs(j.x),abs(j.y)));
     base*=1.-seam*.6;
     vec2 bevel=smoothstep(vec2(.413),vec2(.459),abs(j))*(1.-smoothstep(vec2(.46),vec2(.492),abs(j)));
     extraSlope=.112*sign(j)*bevel;
     rough=.228+.49*seam+.084*cracks;
     bump=1.09;
   }else{
     float broken=smoothstep(.37,.73,noise(p*.78)+.17*noise(p*3.7));
     float stains=1.-smoothstep(.018,.225,runs*runs);
     vec2 chipUV=p*.48+vec2(.13,.37);
     vec3 chips=sq(mapC(1,chipUV));
     base*=mix(vec3(1.),clamp(chips*vec3(2.3,2.95,3.64)+.39,.42,1.39),broken*.74)*(1.-.2*stains);
     extraSlope=(mapC(11,chipUV).rg-.5)*broken*.86+(mapC(19,p*.84).rg-.5)*.55;
     bump=1.53;rough=.79-.084*broken-rain*(.16+.225*stains);
   }
 }else if(m==1||m==31||m==25||m==27||m==14){
   // Metric triplanar projections continue across rails, elbows and caps.
   vec3 w=n*n;w*=w;w/=max(.001,w.x+w.y+w.z);
   vec3 q=P*.87+vec3(.37,.28,.61);
   vec2 side=vec2(q.z,-q.y),top=q.xz,front=vec2(q.x,-q.y);
   vec3 paint=mapC(2,side)*w.x+mapC(2,top)*w.y+mapC(2,front)*w.z;
   vec3 a=mapC(12,side),b=mapC(12,top),c=mapC(12,front);
   float weather=noise(P.xz*1.8+P.y*.36);
   float rust=smoothstep(.085,.325,paint.r-paint.b)*(.27+.66*weather);
   base=mix(base*(.56+.84*paint.g),sq(paint)*vec3(.52,.37,.28),rust*.67);
   float polish=dot(vec3(a.b,b.b,c.b),w);
   vec3 slope=vec3(0.,a.g-.5,a.r-.5)*w.x+vec3(b.r-.5,0.,.5-b.g)*w.y+vec3(c.r-.5,c.g-.5,0.)*w.z;
   if(m==27&&abs(n.y)<.5)slope.y+=.104*cos(19.76*P.y);
   n=normalize(n+(slope-n*dot(slope,n))*1.46);
   rough=clamp(.183+.47*polish+.43*rust-.121*rain,.205,.92);
   metal=mix(m==27?.76:.43,.036,rust);
 }else if(m==2||m==26||m==10){
   layer=m==10?5:3;
   uv=p*(layer==3?.182:.58);
   vec3 paint=mapC(layer,uv);
   float rust=smoothstep(.08,.36,paint.r-paint.b);
   base=layer==5?base*(.52+sq(paint)*6.):mix(base*(.61+paint*.84),sq(paint)*.47,rust*.46);
   rough=layer==5?.61:.32+.38*rust;metal=layer==5?0.:.47-.29*rust;bump=.93;
 }else if(m==36||m==37||m==38||m==42){
   layer=m==38||m==42?8:7;uv=P.xz*.19+P.y*.13;
   vec3 geology=sq(mapC(layer,uv));
   vec3 grass=sq(mapC(7,P.xz*.092));
   if(m==37){
     float grassMix=smoothstep(.122,.28,grass.g+geology.r*.33);
     base=mix(base*vec3(.66,.68,.61),geology*vec3(.68,1.03,.72),.38+.6*grassMix);
   }else if(m==42)base=mix(geology*vec3(.29,.32,.34),grass*vec3(.33,.54,.43),smoothstep(.47,.92,n.y));
   else base*=.23+geology*2.1;
   bump=1.3;
 }else if(m==19){
   float ribs=pow(.5+.5*cos(p.y*205.),5.);
   float fibre=mapC(1,p*vec2(2.7,1.62)).g;
   base*=.44+fibre;
   glow=(base*vec3(1.23,.72,.66)+vec3(.025,.002,.001))*power*(.79-.34*ribs);
   rough=.63;n=normalize(n+vec3(0.,sin(p.y*205.)*.105,0.));
 }
 else if(m==20){base=mix(base,vec3(.6,.5,.36),.6*step(.1,power)*step(.5,fract(p.x*2.5)));base*=.51+mapC(0,p*.46).r;}
 else if(m==32){
   float dust=mapC(0,p*vec2(9.3,4.45)).g;
   float lines=mapC(9,p*vec2(51.6,9.8)).r;
   rough=.085+.254*dust+.117*lines;metal=.47;
   base*=.139+.3*dust+.14*lines;layer=9;uv=p*vec2(36.,7.);bump=.23;
 }
 else if(m==50){base*=.83+.28*mapC(9,uv*3.).r;glow=base*.038;}
 if(bump>0.){
   vec3 nm=mapC(layer+10,uv);
   rough=clamp(rough*(.6+.71*nm.b),.07,.96);
   vec2 du=dFdx(uv),dv=dFdy(uv);
   vec3 t=cross(dy,n),b=cross(n,dx);
   vec3 X=t*du.x+b*dv.x,Y=t*du.y+b*dv.y;
   vec2 slope=clamp(nm.rg-.5+extraSlope,vec2(-.43),vec2(.43))*vec2(1.,-1.)*1.7;
   n=normalize(n+(X*slope.x+Y*slope.y)*bump*inversesqrt(max(1.e-12,max(dot(X,X),dot(Y,Y)))));
 }
 vec3 geometric=normalize(N);
 if(dot(geometric,v)<0.)geometric=-geometric;
 vec3 light=indirect(P+geometric*.28);
 vec4 field=radiance(P+geometric*.46);
 float skyAccess=field.a;
 float top=max(0.,n.y);
 float roof=smoothstep(0.,.86,ao);
 vec3 sky=mix(vec3(.058,.118,.178),vec3(.343,.463,.594),day);
 vec3 ambient=sky*(.45+.55*top)*(.16+.84*skyAccess);
 vec3 bounce=field.rgb*mix(.76,.35,day)+light*mix(.29,.165,day);
 vec3 col=base*(ambient*ao*roof+bounce*ao*ao)*(1.-metal*.66);
 float sh=shadow(geometric);
 col+=brdf(n,v,sun,base,rough,metal)*mix(vec3(.058,.117,.179),vec3(3.13,2.34,1.62),day)*sh*ao;
 ivec3 cell=ivec3(floor(P*vec3(.5,1.,.5)+vec3(64,3,40)));
 uvec4 ids=texelFetch(bins,clamp(cell,ivec3(0),ivec3(127,39,95)),0);
 for(int i=0;i<4;i++){
   int id=int(ids[i]);if(id==0)break;
   vec4 pos=texelFetch(emitters,ivec2(0,id),0);
   vec3 l=pos.xyz-P;float ds=max(.001,dot(l,l));
   float atten=max(0.,1.-ds/(pos.w*pos.w));
   if(dot(n,l)<=0.||atten<=0.)continue;
   vec3 energy=texelFetch(emitters,ivec2(1,id),0).rgb;
   float lightAccess=1.;
   if(quality>=12.&&mirroring<.5&&ds>1.45&&i<2&&d<38.){
     vec3 offset=geometric*.22;
     for(int j=0;j<4;j++){
       vec3 probe=blockUV(P+mix(offset,l,.24+.162*float(j)));
       float occupied=textureLod(occupancy,probe,0.).a;
       if(occupied>0.&&occupied<.5)lightAccess-=.152*inside(probe);
     }
   }
   float micro=max(rough,.157+.07/(.45+ds));
   col+=brdf(n,v,l*inversesqrt(ds),base,micro,metal)*energy*atten*atten*(3.6-day*2.33)/(.69+ds)*(.38+.62*ao)*lightAccess;
 }
 if(torch>.5)col+=brdf(n,v,v,base,rough,metal)*vec3(18.,15.,11.)*smoothstep(.84,.98,dot(-v,forward))/(1.+d*d);
 col+=glow*(1.-.51*day);
 vec3 R=reflect(-v,n);
 float fres=pow(1.-clamp(dot(n,v),0.,1.),5.);
 float sheen=clamp((metal*.56+.037+fres*.69)*(1.-rough*.83),0.,1.);
 if(m>=64)sheen=(.082+.79*fres)*(1.-rough*.6);
 if(metal>.0||wet>.0||rough<.46){
   vec2 envuv=vec2(atan(R.z,R.x)*.159155+.5,.5-asin(clamp(R.y,-1.,1.))*.31831);
   vec3 env=sq(textureLod(skyMap,envuv,rough*5.).rgb)*sky*(.09+.82*skyAccess)+bounce*.37;
   if(wet<.1&&rough<.5&&d<28.&&sheen>.055){
     vec3 ray=localProbe(P+geometric*.41,R,env,rough);
     env=mix(env,ray,1.-smoothstep(12.,28.,d));
   }
   col+=env*sheen*ao;
 }
 if(wet>.0&&P.y<.23&&reflection>.0&&mirroring<.5&&n.y>.46){
   vec4 q=mirrorMat*vec4(P,1.);
   vec2 r=q.xy/q.w*.5+.5;
   vec2 wave=mapC(16,uv*3.+clock*.008).rg-.5;
   vec2 grid=P.xz*2.67;
   vec2 id=floor(grid), delta=fract(grid)-.5;
   float seed=hash(id);
   delta+=.26*(vec2(seed,hash(id+2.))-.5);
   float life=fract(clock*1.36+seed*39.),dist=length(delta);
   float front=dist-life*.39;
   vec2 impact=delta/(dist+.001)*cos(front*121.)*exp(-abs(front)*33.)*(1.-life);
   r+=(n.xz*.009+wave*vec2(.013,.034)*(.24+rough)+impact*.009)*min(1.,9./d);
   col+=vec3(.054,.12,.18)*length(impact)*wet;
   float valid=1.-smoothstep(.44,.5,max(abs(r.x-.5),abs(r.y-.5)));
   float lod=clamp(rough*5.3+.2+log2(1.+d*.064),.62,4.2);
   vec2 blur=vec2(0.,(.0014+.011*rough)*min(1.,12./d));
   vec3 spec=textureLod(mirrorTex,r,lod).rgb*.5;
   spec+=(textureLod(mirrorTex,r+blur,lod+.3).rgb+textureLod(mirrorTex,r-blur,lod+.3).rgb)*.25;
   float reflectance=(.179+.73*fres)*wet*valid;
   col=col*(1.-.48*reflectance)+spec*reflectance;
   sheen=0.;
 }
 materialInfo=vec4(octNormal(normalize(mat3(viewMatrix)*n)),rough,sheen);
 float haze=1.-exp(-d*mix(.0066,.00146,day)*mix(1.,.46,smoothstep(40.,110.,eye.y)));
 vec3 fog=mix(vec3(.037,.073,.112),vec3(.39,.496,.634),day);
 col=mix(col,fog,haze)+light*min(.031,d*.005);
 frag=vec4(max(col,vec3(0)),1.);
}
