// North: thin through-corridor blocks against the cut. East: independent
// paired concrete wings with recessed loggias and full-height lift cores.
void estate_wing(float x,float z,V normal,int bays,int floors,float pitch_size,bool old,RGB core) {
    ++slabs;
    float span=bays*pitch_size,step=old?2.76f:2.91f,depth=old?9.55f:11.62f;
    float h=step*floors;
    RGB render=old?0xc5b18d:0xe6d4b6;
    RGB slab=old?0xb6a98c:0xe3d8bd;
    frame({x,0,z},normal);
    box({0,h*.5f-.29f,0},{span,h+.58f,depth},render,EstateCast,true);
    for(float side:{-1.f,1.f}) {
        V base={0,0,side*(depth*.5f+.064f)};
        bool gallery=old && side<0;
        float inset=gallery?1.31f:(old?.661f:.874f);
        for(int j=0;j<bays;j++) {
            float u=pitch_size*(j+.5f)-span*.5f;
            if(!gallery || j%3==0)
                box(base+V(u-.5f*pitch_size,h*.5f,side*inset*.476f),
                    {old?.145f:.207f,h+.39f,inset+.19f},slab,EstateCast);
        }
        for(int i=0;i<floors;i++) {
            V at=base+Y*(step*i);
            box(at+V(0,.064f,side*inset*.47f),{span+.29f,.183f,inset+.274f},slab,EstateCast);
            box(at+V(0,.289f,side*inset),{span+.13f,.331f,.154f},i==0?core:render,EstateCast);
            if(gallery)box(at+V(0,.667f,side*inset),{span,.667f,.099f},0xc5b794,EstateCast);
            if(i>0)box(at+V(0,1.09f,side*inset),{span,.053,.05},0x737566,Band);
            for(int j=0;j<bays;j++){
                float u=pitch_size*(j+.5f)-span*.5f;
                V bay=at+X*u;
                int id=pick(5)?12+pick(4):pick(12);
                bool lift=!old && j==bays/2;
                if(lift)continue;
                if(i==0){
                    box(bay+V(0,1.19f,side*.045f),{pitch_size*.86f,2.26,.144},0x4c504a,Sheet);
                    if((j+1)%4==0){
                        panel(bay+V(0,1.26f,side*.132f),pitch_size*.86f,2.032f,Display,pick(8),.69f,white,X*side);
                        if(side>0)tube(bay+V(0,2.41f,side*.387f),1.19,0xffd299,2.2,5.4);
                    }
                    continue;
                }
                V q=bay+V(0,step*.585f,side*.029f);
                float w=pitch_size*(old?.758f:.846f);
                panel(q,w,1.58,Sash,id,id<12?.977f:.26f,white,side*X);
                if(!gallery){
                    RGB panel_color=choose({core,render,slab,0xb5aa8c,slab,slab,render});
                    box(bay+V(0,old?.563f:.647f,side*inset),{pitch_size-.113f,old?.417f:.47f,.102f},panel_color,EstateCast);
                }
                tier=1;
                box(q+Z*side*.056f,{.055,1.68,.09},tin,Band);
                if((i*5+j*11)%8==1){
                    box(q+V(w*.265f,-.57f,side*.244f),{.65,.47,.53},0xa19e8a,Enamel);
                    face(q+V(w*.265f,-.57f,side*.521f),X*side*.48,Y*.22,iron,Band);
                }
                for(int b=-2;b<=2;b++)box(bay+V(b*pitch_size*.174f,.829f,side*inset),{.023,.502,.039},0x7f7e6a,Band);
                if((old?pick(3):pick(12))==0){
                    for(int t=-1;t<=1;t++){
                        V hook=bay+V(t*.39f,1.095f,side*(inset+.078f));
                        garment(hook,.338f,r(.34,.78),choose({0xefdec9,0x8e3f2e,0x877579,0x5f655d}),false);
                    }
                }
                tier=0;
            }
        }
        box(base+V(0,h,side*.477f*inset),{span+.4f,.254f,inset+.374f},slab,EstateCast);
        box(base+Y*(h+.33f),{span,.67,.161},render,EstateCast);
        for(float dir:{-1.f,1.f}){
            V end=V(dir*(span*.5f+.109f),h*.5f,side*(depth*.5f-.667f));
            box(end,{.279f,h+.91f,old?.86f:1.43f},core,EstateCast);
            box(end+V(0,-.015f,-side*.723f),{.139,h+.18f,.194f},slab,EstateCast);
        }
        V chute=base+V(old?-span*.451f:0,0,side*(inset*.55f+.218f));
        box(chute+Y*(h*.5f),{old?2.21f:3.268f,h+1.61f,inset+1.25f},core,EstateCast,true);
        for(int i=0;i<floors;i++){
            V window=chute+V(0,i*step+step*.511f,side*(inset*.5f+.638f));
            panel(window,old?.89f:1.424f,1.16,Sash,12+pick(4),.42f,white,X*side);
            box(window+V(0,-.64f,side*.074f),{old?1.106f:1.62f,.08f,.241f},slab,EstateCast);
            if(!old)box(window+V(0,-step*.5f,0),{3.42,.171,.103},slab,EstateCast);
        }
        for(int i=1;i<floors;i++){
            for(float dz:{-2.26f,0.f,2.26f}){
                V p={side*(span*.5f+.028f),step*(i+.562f),dz};
                panel(p,1.086,1.33,Sash,pick(6)?12+pick(4):pick(10),.61f,white,-side*Z);
                box(p-Y*.751f,{.24,.148,1.36},slab,EstateCast);
            }
        }
        box({side*(span*.5f-.092f),h+.279f,0},{.171,.587,depth},render,EstateCast);
        box({side*span*.317f,h+1.139f,.3},{4.32,2.32,4.17},render,EstateCast);
        box({side*span*.317f,h+2.355f,.3},{4.72,.175,4.54},slab,EstateCast);
        for(int j=0;j<4;j++)box({side*span*.194f,h+.218f,j*.85f-1.4f},{1.582,.44,.661},0xb4aca2,Cement);
    }
    box({0,h+.104f,0},{span,.212f,depth},0xa39988,RoofFelt);
    for(float side:{-1.f,1.f}){
        rod({side*span*.39f,h+.26f,-2.82f},{side*span*.39f,h+.26f,3.28f},.095f,steel);
        if(old)antenna({side*span*.32f,h+2.49f,1.14f},3.76f);
    }
    frame();
}
void housing(){
    estate_wing(-64.4f,-47.6f,V(.124f,0,.99228f),12,7,3.2f,true,0xb89469);
    estate_wing(-22.6f,-49.4f,Z,13,8,3.06f,true,0xb98968);
    estate_wing(18.2f,-51.6f,V(.132f,0,.99125f),12,8,3.13f,true,0xb29173);
    estate_wing(81.6f,12,-X,13,12,3.16f,false,0xd19366);
    estate_wing(84.5f,-29,-X,11,13,3.19f,false,0xc58864);
    estate_wing(107.6f,31.4f,Z,11,12,3.166f,false,0xc48260);
    estate_wing(118.24f,-3.f,-X,13,14,3.26f,false,0xca936c);
    estate_wing(67.6f,-75.4f,Z,13,13,3.19f,false,0xd19b75);
    estate_wing(110.6f,-72.2f,Z,11,11,3.21f,false,0xc28e70);
    estate_wing(137.4f,53,-X,11,12,3.22f,false,0xcd9874);
    // Concrete aprons, access roads and the foot of the stabilized rock face.
    face({7,.014f,-39.67f},X*154,-Z*3.28f,0xb4a99a,Pavement);
    face({69,.012f,-14},X*5.99f,-Z*105.9f,0xafaa9f,Pavement);
    face({66.73f,.021f,-54},X*8.213f,-Z*31.99f,0x9c9180,Street);
    face({99,.014f,-.42},X*6.44f,-Z*120,0x928b86,Street);
    for(int j=0;j<9;j++){
        tree(71.53f,31.3f-10.27f*j,r(5.1,8.5),true,true);
        if(j%2) streetlamp(67.81f,30.46f-10.27f*j,5.94);
    }
    for(int j=0;j<15;j++){
        float x=-82.73f+8.59f*j;
        if(j%4!=0)tree(x,-39.17f,r(4.64,6.01),true,true);
        if(j%3==1)streetlamp(x+.81f,-38.66f,6.35f);
    }
    for(int i=0;i<33;i++)tree(r(73,121),r(-64,-56),r(4.1,9.21));
    for(int i=0;i<9;i++)tree(r(50,58),r(-54,-42),r(4,9),true,true);
    escarpment();
    backdrop();
}
