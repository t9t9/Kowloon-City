precision highp sampler2DArray;
precision highp sampler3D;
precision highp usampler3D;
in vec3 P,N;
in vec2 U;
in vec4 C;
flat in int M;
flat in float power;
out vec4 frag;
uniform sampler2DArray maps,prints;
uniform sampler2D home,shop,prop,nearDepth,farDepth,mirrorTex,emitters,skyMap;
uniform sampler3D volume;
uniform usampler3D bins;
uniform vec3 sun,eye,forward;
uniform mat4 nearMat,farMat,mirrorMat;
uniform float clock,day,rain,reflection,torch,quality,shadowOn,mirroring;
float hash(vec2 p){vec3 a=fract(vec3(p.xyx)*vec3(.1031,.11369,.13787));a+=dot(a,a.yzx+19.19);return fract((a.x+a.y)*a.z);}
vec3 sq(vec3 a){return a*a;}
vec3 mapC(int i,vec2 p){return texture(maps,vec3(p,i)).rgb;}
vec3 printC(int i,vec2 p){return sq(texture(prints,vec3(p,i)).rgb);}
vec4 roomTile(float row,float face,vec2 st,float lod){
 vec2 uv=(vec2(face,mod(row,8.))+.5+st*vec2(.46875,-.46875))*.125;
 vec4 t=row>=8.?textureLod(shop,uv,lod):textureLod(home,uv,lod);
 return vec4(sq(t.rgb),t.a);
}
vec3 roomColor(vec3 n,vec3 v,float d,out float frame){
 vec2 tex=U*4.,pane=clamp((fract(tex)-.008)/.984,0.,1.);
 float id=dot(floor(tex),vec2(1.,4.)),seed=round(C.b*255.);
 bool retail=M==85||M>=109;
 float row=retail?id+8.:mod(id+floor(seed*.25),8.);
 vec2 ext=max(C.rg*vec2(8,4),vec2(.16));
 vec3 tangent=normalize(cross(vec3(0,1,0),n));
 vec3 ray=vec3(-dot(v,tangent),-v.y,max(.01,dot(v,n)));
 vec3 o=vec3((pane-.5)*ext*vec2(1,-1)+vec2(0,M==109?.99:.075),0);
 vec3 unit=vec3(3.8,2.85,3.55);
 vec3 scale=unit/vec3(max(unit.xy,ext+.35),M==110?1.88:3.07);
 ray*=scale;o*=scale;
 vec3 farT=(vec3(unit.xy*.5-sign(ray.xy)*o.xy,unit.z))/max(abs(ray),vec3(.001));
 float exitT=min(farT.x,min(farT.y,farT.z));
 vec3 r=o+ray*exitT-vec3(0,0,1.48),a=abs(r);
 float lod=clamp(log2(max(.06,d*.16/ray.z)),0.,4.);
 vec3 base;
 if(a.x>=max(a.y,a.z))base=roomTile(row,r.x>0.?0.:1.,vec2(-r.z*sign(r.x),r.y)/a.x,lod).rgb;
 else if(a.y>=a.z)base=roomTile(row,r.y>0.?2.:3.,vec2(r.x,-r.z*sign(r.y))/a.y,lod).rgb;
 else base=roomTile(row,r.z>0.?4.:5.,vec2(r.x*sign(r.z),r.y)/a.z,lod).rgb;
 for(int i=0;i<2;i++){
   float t=(i==0?.83:.22)/ray.z;
   vec2 st=2.*(o.xy+t*ray.xy)/unit.xy;
   if(t<exitT&&max(abs(st.x),abs(st.y))<1.&&M!=110){
     vec4 layer=roomTile(row,6.+float(i),st,lod);
     base=mix(base,layer.rgb*1.3,layer.a);
   }
 }
 vec2 edge=min(1.-pane,pane)*ext;
 float bar=abs(fract(pane.x*4.+.5)-.5)*ext.x*.25;
 float rail=retail?min(edge.x,edge.y):min(min(edge.x,edge.y),min(bar,abs(pane.y-.19)*ext.y));
 frame=1.-smoothstep(.006,.022+d*.00038,rail);
 vec3 indoor=retail?vec3(1.,.87,.67):id<8.?vec3(1.,.63,.32):vec3(.53,.9,1.);
 float strength=(!retail&&id>=12.)?.049:power;
 float haze=(1.-smoothstep(.02,.19,rail))*.106+.062*mapC(1,pane*vec2(6,.74)+seed).g;
 return mix((base+.004)*indoor*strength*mix(1.15,.56,day),vec3(.105,.086,.07),haze)*(1.-frame);
}
float shade(sampler2D dep,vec3 q,float bias){
 vec2 t=1./vec2(textureSize(dep,0));
 float lit=0.;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
    lit+=step(q.z-bias,textureLod(dep,q.xy+vec2(i,j)*t,0.).r);
 return lit/9.;
}
float shadow(vec3 n){
 if(shadowOn<.5)return 1.;
 vec3 q=(nearMat*vec4(P+n*.024,1)).xyz*.5+.5;
 float edge=max(abs(q.x-.5),abs(q.y-.5));
 float bias=.00015+.00028*(1.-max(dot(n,sun),0.));
 if(edge<.46)return shade(nearDepth,q,bias);
 vec3 w=(farMat*vec4(P+n*.065,1)).xyz*.5+.5;
 float l=max(abs(w.x-.5),abs(w.y-.5))>.496?1.:shade(farDepth,w,bias*1.7);
 if(edge<.49)l=mix(shade(nearDepth,q,bias),l,smoothstep(.46,.49,edge));
 return l;
}
vec3 brdf(vec3 n,vec3 v,vec3 l,vec3 base,float rough,float metal){
 float nl=max(dot(n,l),0.),nv=max(dot(n,v),.01);
 vec3 h=normalize(v+l);
 float a=max(.045,rough*rough),a2=a*a,nh=max(dot(h,n),0.);
 float den=nh*nh*(a2-1.)+1.;
 float k=.5*a;
 float spec=a2/(12.566*den*den*mix(nl,1.,k)*mix(nv,1.,k));
 vec3 f0=mix(vec3(.04),base,metal);
 return nl*((1.-metal)*base+min(spec,8.)*mix(f0,vec3(1),pow(1.-clamp(dot(h,v),0.,1.),5.)));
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
 vec2 uv=p;
 int layer=9;
 vec3 dx=dFdx(P),dy=dFdy(P);
 if(m==52){
   vec4 tex=texture(prop,p);
   if(tex.a<.35)discard;
   base=pow(tex.rgb,vec3(2.24));ao=.78;
 }else if(m>=64){
   float f;glow=roomColor(n,v,d,f);
   base=mix(vec3(.028,.046,.056),vec3(.032,.027,.019),f);
   metal=.45;rough=.16+.5*f;
 }else if(m==51){
   vec4 spr=texture(prints,vec3(p,6.));
   if(spr.a<.42)discard;
   base*=sq(spr.rgb)*1.3;glow=base*.13;
 }else if(m==4){glow=base*power;rough=.18;}
 else if(m==7){
   float stroke=printC(0,p).r;
   float halo=textureLod(prints,vec3(p,0),3.).r;
   glow=base*(9.5*stroke+1.1*halo)+vec3(.71*stroke);
   base=vec3(.028,.018,.013)+.17*base*stroke;
 }else if(m==17){
   base=mix(vec3(.86,.64,.41),vec3(.24,.012,.005),printC(1,p).r)*(.48+sq(mapC(1,p*4.)).g*2.);
   glow=base*power;
 }else if(m==8||m==9||m==22){
   base=printC(m==8?2:m==9?3:4,p);
   if(m!=9)glow=base*power;
 }else if(m==18||m==28){
   vec3 wall=printC(5,(p*vec2(.318,.333)+floor(mod(power*vec2(7.,13.),vec2(6.,5.))))/vec2(6.,5.33));
   base*=wall*1.44+.05;glow=wall*max(wall.r-wall.b,0.)*(1.-day);
 }else if(m==5||m==13||m==43||m==40||m==33){
   layer=6;uv=p*.276;
   if(m==40)uv=P.xz*.29;
   vec3 rock=mapC(6,uv);
   float grit=mapC(9,uv*2.1).r;
   float pool=smoothstep(.29,.59,grit*.51+rock.r*.49);
   vec2 tile=p*vec2(1.57,2.34);
   tile.x+=step(.5,fract(tile.y*.5))*.5;
   vec2 j=abs(fract(tile+rock.g*.028)-.5);
   float gap=m==13?smoothstep(.472,.499,max(j.x,j.y)):0.;
   if(m==40&&power>.5&&power<2.5)gap=.36*(1.-smoothstep(0.,.035,abs(fract(p.y*.64)-.51)));
   if(m==40&&power==3.&&((abs(p.x-.5)<.01&&fract(p.y*.168)>.56)||abs(p.x-.5)>.47))base=vec3(.95,.82,.59);
   wet=rain*(1.-gap)*(.38+.62*pool);
   base*=mix(.98,.34,wet*(m==40?.42:1.))*(.27+rock*1.32)*(.93+.14*hash(floor(tile)))*(1.-gap*.76);
   rough=mix(.72,.085,wet);bump=mix(1.08,.11,wet);
 }else if(m==0||m==15||m==30||m==35||m==6||m==39){
   layer=(m==6||m==35)?4:(m==15?1:0);
   uv=p*(layer==4?.42:.257);
   vec3 wall=sq(mapC(layer,uv));
   float runs=mapC(0,p*vec2(.54,.086)).g;
   float cracks=mapC(1,p*.54).g;
   base*=clamp(wall*(layer==4?6.:3.3)+.12,.13,1.5)*(.33+runs*.89+cracks*.39);
   if(layer==4){vec2 j=abs(fract(p*8.8)-.5);base*=1.-smoothstep(.44,.5,max(j.x,j.y))*.59;}
   bump=1.52;rough=layer==4?.29:.72-.14*rain;
 }else if(m==1||m==31||m==25||m==27||m==2||m==26||m==10||m==14){
   layer=m==10?5:(m==2||m==26?3:2);
   vec3 w=abs(n);
   uv=layer==2?(w.y>max(w.x,w.z)?P.xz:(w.x>w.z?P.zy:P.xy))*.87:p*(layer==3?.182:.58);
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
 }else if(m==19){glow=base*power*.72;}
 else if(m==20){base=mix(base,vec3(.6,.5,.36),.6*step(.1,power)*step(.5,fract(p.x*2.5)));base*=.51+mapC(0,p*.46).r;}
 else if(m==32){rough=.18;metal=.53;base*=.27;}
 else if(m==50){base*=.83+.28*mapC(9,uv*3.).r;glow=base*.038;}
 if(bump>0.){
   vec3 nm=mapC(layer+10,uv);
   rough=clamp(rough*(.6+.71*nm.b),.07,.96);
   vec2 du=dFdx(uv),dv=dFdy(uv);
   vec3 t=cross(dy,n),b=cross(n,dx);
   vec3 X=t*du.x+b*dv.x,Y=t*du.y+b*dv.y;
   vec2 slope=(nm.rg-.5)*vec2(1.,-1.)*1.7;
   n=normalize(n+(X*slope.x+Y*slope.y)*bump*inversesqrt(max(1.e-12,max(dot(X,X),dot(Y,Y)))));
 }
 vec3 light=indirect(P+n*.29);
 float top=max(0.,n.y);
 float roof=smoothstep(0.,.8,ao);
 vec3 sky=mix(vec3(.053,.099,.15),vec3(.295,.422,.568),day);
 vec3 col=base*(sky*(.48+.56*top)*ao*roof+light*.61*ao*ao);
 float sh=shadow(n);
 col+=brdf(n,v,sun,base,rough,metal)*mix(vec3(.071,.123,.195),vec3(2.82,2.12,1.41),day)*sh*ao;
 ivec3 cell=ivec3(floor(P*vec3(.5,1.,.5)+vec3(64,3,40)));
 uvec4 ids=texelFetch(bins,clamp(cell,ivec3(0),ivec3(127,39,95)),0);
 for(int i=0;i<4;i++){
   int id=int(ids[i]);if(id==0)break;
   vec4 pos=texelFetch(emitters,ivec2(0,id),0);
   vec3 l=pos.xyz-P;float ds=max(.001,dot(l,l));
   float atten=max(0.,1.-ds/(pos.w*pos.w));
   vec3 energy=texelFetch(emitters,ivec2(1,id),0).rgb;
   col+=brdf(n,v,l*inversesqrt(ds),base,rough,metal)*energy*atten*atten*(2.61-day*1.47)/(.76+ds)*(.52+.48*ao);
 }
 if(torch>.5)col+=brdf(n,v,v,base,rough,metal)*vec3(18.,15.,11.)*smoothstep(.84,.98,dot(-v,forward))/(1.+d*d);
 col+=glow*(1.-.46*day);
 vec3 R=reflect(-v,n);
 float fres=pow(1.-max(dot(n,v),0.),4.);
 if(metal>.0||wet>.0){
   vec2 envuv=vec2(atan(R.z,R.x)*.159155+.5,.5-asin(clamp(R.y,-1.,1.))*.31831);
   col+=sq(textureLod(skyMap,envuv,rough*5.).rgb)*sky*(.017+metal*.112+fres*.13)*ao;
 }
 if(wet>.0&&P.y<.23&&reflection>.0&&mirroring<.5&&n.y>.46){
   vec4 q=mirrorMat*vec4(P,1.);
   vec2 r=q.xy/q.w*.5+.5;
   vec2 wave=mapC(16,uv*3.+clock*.008).rg-.5;
   vec2 grid=P.xz*2.75;
   vec2 id=floor(grid), delta=fract(grid)-.5;
   float seed=hash(id);
   delta+=.26*(vec2(seed,hash(id+2.))-.5);
   float life=fract(clock*1.16+seed*39.),dist=length(delta);
   float front=dist-life*.39;
   vec2 impact=delta/(dist+.001)*cos(front*121.)*exp(-abs(front)*33.)*(1.-life);
   r+=n.xz*.024+wave*vec2(.031,.104)*(.39+rough)+impact*.019;
   col+=vec3(.074,.13,.18)*length(impact)*wet;
   float valid=1.-smoothstep(.435,.5,max(abs(r.x-.5),abs(r.y-.5)));
   col+=texture(mirrorTex,r).rgb*valid*(.205+1.12*fres)*wet*reflection;
 }
 float haze=1.-exp(-d*mix(.0066,.00146,day)*mix(1.,.46,smoothstep(40.,110.,eye.y)));
 vec3 fog=mix(vec3(.037,.073,.112),vec3(.39,.496,.634),day);
 col=mix(col,fog,haze)+light*min(.031,d*.005);
 frag=vec4(max(col,vec3(0)),1.);
}

