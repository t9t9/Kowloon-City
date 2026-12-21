// Integrate single scattering up to the visible surface. Primary-light
// visibility comes from the outer cascade. Lamps use the same linear light
// grid as the facade shader, modulated by the traced sky visibility.
precision highp sampler3D;
varying vec2 p;
uniform sampler2D zbuf,farDepth;
uniform sampler3D volume,probes;
uniform vec3 eye,sun;
uniform mat4 inv,farMat;
uniform float day,rain,steps,clock;
float hash(vec2 v){return fract(52.982*fract(dot(v,vec2(.06711,.005837))));}
void main(){
 vec4 endPoint=inv*vec4(p*2.-1.,texture2D(zbuf,p).r*2.-1.,1.);
 vec3 ray=endPoint.xyz/endPoint.w-eye;
 float distance=length(ray);
 ray/=max(distance,.001);
 float lengthLimit=min(distance,mix(48.,76.,day));
 float delta=lengthLimit/steps;
 float t=(.15+.7*hash(gl_FragCoord.xy))*delta;
 float trans=1.;
 vec3 sum=vec3(0.);
 float phase=pow(max(0.,dot(ray,sun)),7.);
 vec3 tint=mix(vec3(.065,.14,.224),vec3(.293,.384,.49),day);
 vec3 direct=vec3(.95,.78,.51)*day*(.21+.72*phase);
 vec3 pos=eye+ray*t;
 vec3 shadow=(farMat*vec4(pos,1.)).xyz*.5+.5;
 vec3 dShadow=(farMat*vec4(ray*delta,0.)).xyz*.5;
 for(int i=0;i<42;i++){
   if(float(i)>=steps)break;
   if(pos.y<34.&&pos.y>-2.){
     vec3 uv=(pos+vec3(64.,2.,36.))/vec3(128.,40.,72.);
     vec3 edge=min(uv,1.-uv)*vec3(64.,20.,36.);
     float local=smoothstep(0.,1.,min(edge.x,min(edge.y,edge.z)));
     vec4 field=textureLod(probes,uv,0.);
     float access=mix(1.,field.a,local);
     vec3 lp=(pos+vec3(96.5,4.5,64.5))/vec3(192.,48.,160.);
     vec3 lamps=textureLod(volume,lp,0.).rgb*local;
     float sunlight=step(shadow.z-.0003,textureLod(farDepth,shadow.xy,0.).r);
     float drift=sin(pos.z*.57+pos.x*.38+clock*.136)*sin(pos.x*.91-pos.y*.69-clock*.173);
     float density=(.0024+rain*.0117)*exp(-max(0.,pos.y-1.)*.14)*(.91+.21*drift);
     density*=(1.-smoothstep(26.,34.,pos.y))*(.54+.64*smoothstep(2.,13.,delta*float(i)));
     vec3 source=tint*(.56+.55*access)+direct*sunlight;
     source+=lamps*(.28-.14*day)+local*field.rgb*field.rgb*1.13;
     float scatter=1.-exp(-delta*density);
     sum+=trans*scatter*source;
     trans*=1.-scatter;
   }
   pos+=ray*delta;
   shadow+=dShadow;
 }
 gl_FragColor=vec4(sum,trans);
}
