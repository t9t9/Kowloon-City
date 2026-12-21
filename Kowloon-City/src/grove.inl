// Broadleaf trees have an opaque, tapered skeleton. Only terminal sprays
// use cutouts. Their UVs are inset inside a padded 4 by 2 atlas.
void spray(V foot,V axis,float width,float roll,int tile,RGB dye,float light,int detail=0){
    V normal=axis.normalized();
    V side=(fabsf(normal.y)>.94f?X:Y).cross(normal).normalized().rotated(normal,roll);
    V u=side*width*.5f,top=foot+axis;
    UV uv((tile%4+.005f)/4,(tile/4+.005f)/2);
    C pigment=color(dye);
    pigment.a=std::clamp(light,.24f,1.f);
    auto& mesh=sprays[{detail,int(floorf(foot.x/32)),int(floorf(foot.y/32)),int(floorf(foot.z/32))}];
    mesh.quad(top-u,top+u,foot+u,foot-u,pigment,{0,0},uv,uv+UV(.2475f,.495f));
}

void tree(float x,float z,float h,bool near=false,bool solid=false){
    tree_count++;
    V base=on_ground(x,z,-.136f);
    if(solid)hit(base+Y*(h*.216f),{.048f*h,.441f*h,.048f*h});
    // Isolate branching from the old district layout sequence. Changing a
    // twig must never move a building, path or collision shape downstream.
    const auto layout=rng;
    rng.seed(uint32_t(73191+int((x+400)*4071)+int((z+400)*11693)));
    int old_tier=tier;
    tier=0;
    const int kind=pick(4);
    const float spread=kind==0?.348f:kind==1?.202f:r(.22,.307);
    const float radius=h*(kind==0?.031f:kind==1?.018f:.022f);
    const int segments=near?11:6;
    const RGB bark=choose({0x766558,0x756456,0x605547,0x6f5b46,0x6b6957});
    const RGB dye=choose({0x708443,0x6f8a56,0x6f8341,0x839954,0x668458,0x879c53,0x758f51});
    float phase=r(0,tau);
    auto heading=[](float a){return V(cosf(a),0,sinf(a));};
    V lean=heading(phase)*r(.018f,.056f);
    V root=base+(lean*.39f+Y*.132f)*h;
    V fork=base+(lean+Y*r(.287f,.397f))*h;
    V spire=fork+(Y*.327f-lean*.91f)*h;
    rod(base,root,radius*1.55f,bark,Bark,segments,.64f);
    rod(root,fork,radius,bark,Bark,segments,.793f);
    rod(fork,spire,radius*.76f,bark,Bark,segments,.235f);
    if(near){
        // Buttress roots taper into the slope, following its actual height.
        tier=1;
        for(int j=0;j<7;j++){
            auto radial=heading(phase+2.4f*j);
            V t=base+radial*r(.058,.148)*h;
            V toe=on_ground(t.x,t.z,-.047f);
            V bend=root.lerp(toe,.47f)-Y*.024f*h;
            rod(root,bend,radius*r(.35,.63),bark,Bark,6,.59f);
            rod(bend,toe,radius*.292f,bark,Bark,5,.137f);
        }
        tier=0;
    }
    int arms=near?10:7;
    for(int i=0;i<arms;i++){
        float progress=float(i)/(arms-1);
        float angle=i*2.39996f+phase+r(-.27,.27);
        V out=heading(angle),side=Y.cross(out);
        V start=fork.lerp(spire,progress*.89f);
        float reach=spread*h*r(.64,1.04)*sqrtf(1-progress*.94f);
        V elbow=start+out*(reach*.52f)+Y*h*r(.057,.143)+side*h*r(-.056,.056);
        V crown=start+out*reach+Y*h*r(.193,.275)+side*h*r(-.052,.052);
        float girth=radius*(.56f-.32f*progress);
        rod(start,elbow,girth,bark,Bark,near?7:4,.663f);
        rod(elbow,crown,girth*.69f,bark,Bark,near?6:4,.221f);
        int forks=near?4:2;
        for(int k=0;k<forks;k++){
            V shoot=crown;
            if(k){
                V junction=elbow.lerp(crown,r(.07,.71));
                V d=heading(angle+(k==1?-1.12f:k==2?1.48f:3.22f)+r(-.53,.53));
                shoot=junction+h*(Y*r(.058,.18)+d*r(.042,.122));
                rod(junction,shoot,girth*.336f,bark,Bark,near?5:3,.251f);
            }
            // Fans extend from the actual twigs. No camera-facing billboards.
            int count=near?7:4;
            float spin=r(0,tau);
            for(int j=0;j<count;j++){
                V radial=heading(spin+j*2.39996f);
                V dir=(radial+out*.33f+Y*r(-.83f,1.31f)).normalized();
                if(j==0)dir=(radial*.39f+Y).normalized();
                float len=h*(near?r(.105,.189):r(.167,.265));
                float energy=std::clamp((shoot.y-base.y)/h*.92f+dir.y*.157f+r(-.07,.17),.31f,1.f);
                int tile=(near && j>=3?0:4)+pick(4);
                float twist=r(-1.29,1.31);
                int detail=near && j>=5?1:0;
                spray(shoot,dir*len,len*r(.86,1.32),twist,tile,dye,energy,detail);
                if(near && j<3){
                    tier=1;
                    V twig=shoot+dir*len*.41f;
                    rod(shoot,twig,girth*.143f,bark,Bark,4,.4f);
                    tier=0;
                }
            }
        }
    }
    // Preserve the placement stream used for the surrounding streets.
    rng=layout;
    rng.discard(4+(near?9*(5+3*4+104*6):5*5));
    tier=old_tier;
}

