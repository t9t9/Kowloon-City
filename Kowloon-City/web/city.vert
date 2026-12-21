in vec4 tint;
in float materialId;
in float strength;
out vec3 P,N;
out vec2 U;
out vec4 C;
flat out int M;
flat out float power;
uniform float clock;
uniform float item;
void main(){
  vec3 p=position;
  M=item>0.?52:int(materialId+.5);
  C=tint; power=strength; U=uv;
  if(M==50){
    float w=dot(p,vec3(.44,.23,.37));
    float a=sin(clock*1.47-w-uv.y)+.22*sin(2.7*clock+uv.x*5.-uv.y*3.2);
    p+=vec3(sin(strength),0.,cos(strength))*a*.052*clamp(uv.y,0.,1.);
  }
  if(M==51)p.x+=.038*sin(clock*1.2+p.y+.23*p.z)*uv.y;
  if(item==2.)p.x+=.008*smoothstep(.45,1.,p.y)*sin(clock*1.38+p.z*17.);
  P=(modelMatrix*vec4(p,1.)).xyz;
  N=normalize(mat3(modelMatrix)*normal);
  gl_Position=projectionMatrix*viewMatrix*vec4(P,1.);
}
