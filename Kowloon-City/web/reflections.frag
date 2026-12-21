// View-space contact light and reflection rays. The main pass already
// contains off-screen radiance and the full planar street reflection.
precision highp usampler3D;
uniform usampler3D bins;
uniform sampler2D emitters;
uniform mat4 cameraWorld,worldView;
uniform vec3 sun;
uniform float day;
varying vec2 p;
uniform sampler2D src,zbuf,materials;
uniform vec2 lens,px;
uniform float taps;
float depthAt(vec2 uv){return .05/(1.-textureLod(zbuf,uv,0.).r*.99991468);}
vec3 viewAt(vec2 uv){return vec3((2.*uv-1.)*lens,-1.)*depthAt(uv);}
vec3 decodeNormal(vec2 e){
 vec2 xy=e*2.-1.;
 vec3 n=vec3(xy,1.-abs(xy.x)-abs(xy.y));
 n.xy+=clamp(-n.z,0.,1.)*mix(vec2(1.),vec2(-1.),step(0.,n.xy));
 return normalize(n);
}
vec2 screenAt(vec3 pt){return .5-.5*pt.xy/(pt.z*lens);}
float pattern(vec2 v){return fract(52.982*fract(dot(v,vec2(.06711,.005837))));}
// Trace short, receiver-side shadows toward visible local sources.
// Limit the tested depth span so a distant foreground edge cannot shadow
// a building on the other side of a street.
float blockers(vec3 point,vec3 n,vec3 ray,float span){
 float z=-point.z;
 float bias=.009+.0013*z;
 vec3 origin=point+n*bias;
 float blocker=0.;
 for(int i=0;i<13;i++){
   float t=(float(i)+.5)/13.;
   vec3 test=origin+ray*span*t*(.3+.7*t);
   if(test.z>-.06)break;
   vec2 uv=screenAt(test);
   vec2 edge=abs(uv-.5);
   if(max(edge.x,edge.y)>.499)break;
   float dz=-test.z-depthAt(uv);
   float occluder=smoothstep(bias,2.3*bias,dz)*(1.-smoothstep(.078,.22+t*.09,dz));
   blocker=max(blocker,occluder*(1.-t*t));
 }
 return blocker;
}
float contactShadow(vec3 point,vec3 n){
 vec3 world=(cameraWorld*vec4(point,1.)).xyz;
 vec3 sunlight=mat3(worldView)*sun;
 float contact=0.;
 if(day>.01&&dot(n,sunlight)>.05)
   contact=day*.46*blockers(point,n,sunlight,.84);
 if(day<.9){
   ivec3 cell=ivec3(floor(world*vec3(.5,1.,.5)+vec3(64,3,40)));
   uvec4 ids=texelFetch(bins,clamp(cell,ivec3(0),ivec3(127,39,95)),0);
   float weight=.047;
   float amount=0.;
   for(int i=0;i<2;i++){
     int id=int(ids[i]);if(id==0)break;
     vec4 lamp=texelFetch(emitters,ivec2(0,id),0);
     vec3 delta=mat3(worldView)*(lamp.xyz-world);
     float dist=length(delta);
     vec3 ray=delta/max(.001,dist);
     float facing=dot(n,ray);
     if(facing<.05||dist>=lamp.w)continue;
     vec3 energy=texelFetch(emitters,ivec2(1,id),0).rgb;
     float power=max(max(energy.r,energy.g),energy.b);
     float w=facing*(1.-dist/lamp.w)*power/(.5+dist*dist);
     weight+=w;
     amount+=w*blockers(point,n,ray,min(.69,dist*.85));
   }
   contact+=.61*(1.-day)*amount/weight;
 }
 return contact*(1.-smoothstep(12.,28.,-point.z));
}
vec3 reflectHit(vec3 origin,vec3 ray,float rough){
 float d=-origin.z;
 float stride=clamp(.007*d,.024,.188);
 float t=stride*1.6;
 float last=0.;
 for(int i=0;i<28;i++){
   vec3 a=origin+ray*t;
   if(a.z>-.06)break;
   vec2 uv=screenAt(a);
   vec2 edge=abs(uv-.5);
   if(max(edge.x,edge.y)>.499)break;
   float delta=-a.z-depthAt(uv);
   if(delta>0.&&delta<.07+stride*1.7&&i>0){
     float high=t,low=last;
     for(int j=0;j<4;j++){
       float mid=(low+high)*.5;
       vec3 test=origin+ray*mid;
       if(-test.z>depthAt(screenAt(test)))high=mid;
       else low=mid;
     }
     a=origin+ray*high;
     uv=screenAt(a);
     float error=abs(-a.z-depthAt(uv));
     if(error>.084+d*.007)break;
     vec3 hitNormal=decodeNormal(textureLod(materials,uv,0.).rg);
     float hit=smoothstep(.02,.42,dot(hitNormal,-ray))*smoothstep(.065,.32,high);
     hit*=1.-smoothstep(.38,.495,max(edge.x,edge.y));
     hit*=1.-smoothstep(5.,14.,high);
     vec2 blur=vec2(1.52,1.07)*px*rough*min(6.,high*4.);
     vec3 c=textureLod(src,uv,0.).rgb*.5+
       .25*(textureLod(src,uv-blur,0.).rgb+textureLod(src,uv+blur,0.).rgb);
     return min(c,vec3(3.45))*hit;
   }
   last=t;
   t+=stride;
   stride*=1.147;
 }
 return vec3(0.);
}
void main(){
 vec3 point=viewAt(p);
 float z=-point.z;
 if(z>115.){gl_FragColor=vec4(0.);return;}
 vec4 surface=texture2D(materials,p);
 vec3 n=decodeNormal(surface.rg);
 vec3 base=texture2D(src,p).rgb;
 float fade=1.-smoothstep(48.,115.,z);
 float worldRadius=clamp(.34+.024*z,.36,1.9);
 vec2 radius=clamp(worldRadius/(2.*z*lens),px*4.,px*52.);
 vec2 q=vec2(1.,0.);
 float phase=pattern(gl_FragCoord.xy)*1.36;
 q=vec2(cos(phase),sin(phase));
 float occ=0.;
 vec3 bounce=vec3(0.);
 for(int i=0;i<24;i++){
   if(float(i)>=taps)break;
   q=mat2(-.737,.676,-.676,-.737)*q;
   float u=(float(i)+.96)/taps;
   vec2 tc=p+q*radius*(.066+.934*u*u);
   vec3 delta=viewAt(tc)-point;
   float r2=dot(delta,delta);
   float angle=clamp((dot(n,delta)-.003-.00072*z)*inversesqrt(.000002+r2)-.076,0.,1.);
   float factor=angle*max(0.,1.-r2/(worldRadius*worldRadius));
   occ+=factor;
   if(i%2==0&&factor>.01)bounce+=factor*min(textureLod(src,tc,0.).rgb,vec3(2.85));
 }
 float normalizer=fade/max(taps,1.);
 float darkening=min(.65,occ*normalizer*2.15);
 if(z<28.&&taps>=20.&&max(max(base.r,base.g),base.b)<1.)
   darkening+=contactShadow(point,n)*(1.-darkening);
 vec3 result=min(base+.018,vec3(1.))*bounce*normalizer*.62;
 if(surface.a>.05&&surface.b<.53&&z<30.){
   vec3 v=normalize(point);
   vec3 ray=reflect(v,n);
   float amount=surface.a*(1.-smoothstep(.18,.53,surface.b))*(1.-smoothstep(17.,30.,z));
   result+=amount*.79*reflectHit(point+n*max(.014,.0018*z),ray,surface.b);
 }
 gl_FragColor=vec4(result,darkening);
}
