// Surface-mounted services follow the parcel lines. Pipe couplings, fire
// risers, cable saddles and projecting signs are separate from the window mesh.
void street_services(){
    rng.seed(414352);
    for(float s:{-1.f,1.f}){
        frame({54.11f*s,0,0},X*s);
        for(float x:{-24.75f,-16.74f,-8.426f,8.468f,16.68f,24.402f}){
            V base={x,3.59f,.468f};
            // The recessed end buildings use a longer wall tie.
            float height=r(19.21f,26.47f);
            tier=1;
            for(float u:{-.097f,.079f}) {
                V riser=base+X*u;
                rod(riser,riser+Y*height,u<0?.047f:.069f,u<0?0x847258:0x61746d,Band,8);
                for(float h=.671f;h<height;h+=2.31f){
                    V q=riser+Y*h;
                    rod(q,q+Y*.092f,.086f,iron,Metal,7);
                    if(u>0)rod(q,q-Z*(std::abs(x)>21?1.81f:.735f),.027f,iron,Metal,4);
                }
                V end=riser+Y*height;
                rod(end,end-Z*(std::abs(x)>21?1.81f:.735f),.06f,iron,Metal,6);
            }
            if(std::abs(x)<23.f) {
                box(base+Y*.59f,{.621,.768,.37},0x607a70,Band);
                panel(base+Y*.63f+Z*.19f,.461,.318,Label,8,.1f);
                for(int i=-2;i<=2;i++)box(base+V(.071f*i,.278,.201),{.031,.162,.017},iron,Metal);
            }
            tier=0;
        }
        for(int j=0;j<4;j++){
            V a={-24.72f,4.693f+j*.137f,.81f+j*.04f};
            for(int i=0;i<6;i++){
                V b={-24.72f+(i+1)*8.231f,4.687f+j*.142f+r(-.135,.124),.71f+j*.023f};
                tier=1;
                cable(a,b,r(.321f,.937f),r(.017f,.031f),j?wire:iron,12);
                if(j==0)rod(a,a-Z*(i?1.f:2.f),.032f,iron,Metal,6);
                a=b;
                tier=0;
            }
        }
        for(float x:{-21.91f,-5.061f,9.89f,21.91f}){
            V hinge={x,3.716f,.264f},slope={0,-.618f,1.646f};
            RGB tint=choose({0x843e34,0x365f53,0x695843,0x435960});
            face(hinge+slope*.5f,X*3.51f,-slope,tint,Canopy,1.f);
            face(hinge+slope*.5f-Y*.019f,-X*3.51f,-slope,tint,Canopy,1.f);
            box(hinge+slope,{3.516,.158,.064},tint,Band);
            for(float u:{-1.65f,1.65f}) {
                V q=hinge+X*u;
                rod(q+slope,q-Y*.97f-Z*1.04f,.031f,iron);
                rod(q+slope,q+Y*.88f-Z*.36f,.013f,iron,Metal,4);
            }
        }
        for(float end:{1.f,-1.f}){
            frame({s*28.99f,0,15.72f*end},Z*end);
            // Occasional boxed-in crossings join the closely packed volumes.
            float h=end*s>0?13.2f:20.17f;
            box({0,h,0},{4.25,2.784,2.774},0x72776d,Sheet);
            for(float side:{1.f,-1.f}){
                V q={0,h+.161f,side*1.402f};
                panel(q,3.964f,1.559f,Sash,side>0?10:2,.79f,white,X*side);
                for(int i=-3;i<=3;i++)box(q+X*.648f*i,{.067,1.722f,.079},iron,Metal);
                box(q-Y*.82f,{4.171,.109,.238},0x576c67,Band);
                V a=q+V(-1.92f,-1.41,side*.173f);
                for(int i=0;i<4;i++)rod(a+Y*.089f*i,a+Y*.089f*i+X*3.965f,.038f,iron);
            }
            box({0,h+1.421f,0},{4.43,.16,3.176},0x847d70,RoofFelt);
            for(float dx:{-1.f,1.f}){
                rod({dx*1.98f,h-2.552f,0},{dx*.76f,h-1.337f,0},.079f,iron);
            }
            frame({s*40.1f,0,end*25.721f},Z*end);
            for(float y:{4.682f,7.872f,8.146f,16.519f}){
                tier=1;
                V a={-12.98f,y,.982};
                for(int j=0;j<4;j++){
                    V b=a+V(6.49f,.184f,.032f);
                    cable(a,b,r(.29f,1.32f),.023f,wire,12);
                    rod(a,a-Z*2.398f,.023f,iron,Metal,5);
                    a=b;
                }
                tier=0;
            }
        }
    }
    frame();
}
