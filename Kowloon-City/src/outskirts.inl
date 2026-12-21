// Service courts between the new estates and the distant hills. They are
// deliberately lower and more widely spaced than the central tenements.
void finish_land(){
    rng.seed(19720317);
    for(int j=0;j<4;j++){
        float x=145.5f+j*13,z=-38+28.f*j;
        frame({x,0,z},-X);
        int h=9+pick(4);
        box({0,h*1.46f,0},{28.83f,h*2.92f,11},0xc2ac96,EstateCast);
        for(int f=0;f<h;f++){
            box({0,f*2.92f+.23f,5.832f},{28.94,.49,1.17},0xd1ba9f,EstateCast);
            for(int u=-4;u<=4;u++){
                panel({u*3.195f,f*2.92f+1.61f,5.522f},2.52,1.59,Sash,pick(5)?12+pick(4):pick(12),.67f);
            }
        }
        for(int i=-9;i<=9;i++)box({1.592f*i,h*1.46f,5.961f},{.103f,h*2.928f,.44},0xbba488,EstateCast);
        box({2.16f,h*2.92f+1.431f,.541f},{6.37f,2.86,6.51f},0xb89976,EstateCast);
        for(float u:{-1.f,1.f})face({u*14.43f,h*1.46f,0},-Z*u*10.47f,Y*h*2.874f,0xd6c9ac,Door,r(8,20));
        frame();
    }
    for(int j=0;j<8;j++){
        float x=105.48f+6.31f*j;
        shanty(x,72.28f,-Z,5.96f,9.39f,choose({0x898275,0x968974,0xa09471,0x5e7367}));
    }
    for(int i=0;i<89;i++)tree(r(102,161),r(80,97),r(4.84f,8.91f));
    for(int i=0;i<82;i++)tree(r(12,104),r(-108,-87),r(4.06,9.64));
    for(int i=0;i<43;i++)tree(r(141,151),r(6,65),r(4.02,7.32));
    for(int i=0;i<21;i++)tree(r(89,96),r(80,102),r(4,7.16));
    for(int n=0;n<4;n++){
        V a={-103.1f+4.71f*n,0,-52.f};
        shanty(a.x,a.z,Z,4.6f,6.17f,n%2?0x718269:0xa08d74);
        if(n%2==0)tree(a.x,-46.46f,r(4.1,5.32),true,true);
    }
    for(float u:{-101.21f,-93.68f,-86.f,-34.04f,26.4f,36.32f})streetlamp(u,-29.12f,5.8f,true);
    // Distressed temporary compound and two low masonry terraces by the park.
    for(auto p:{UV(-26,62),UV(-27.75f,72),UV(-37.5f,59),UV(-32.84f,81),UV(-26.12f,91),
                UV(-51.13f,64.22f),UV(-42,90.21f),UV(-88.72f,81.03f),UV(-79.31f,88.1f)}) {
        tree(p.x,p.y,r(3.5f,6.24f),true,true);
        for(int j=0;j<35;j++)scrub(p.x+r(-1.31,1.31),p.y+r(-1.61,1.61),r(.083f,.61f));
    }
    for(auto p:{UV(-32,64),UV(-27,85),UV(-46.41f,95),UV(-63.71f,72.2f)}){
        float x=p.x,z=p.y;
        V a=on_ground(x,z,-.09f);
        V b=on_ground(x+5.1f,z,-.09f);
        V c=on_ground(x+5.1f,z+4.6f,-.09f);
        wall_between(a,b,.52f,.341f,0xb48e65);
        wall_between(b,c,.49f,.304f,0xc39f74);
        for(int j=0;j<28;j++){
            V q=on_ground(x+r(.04,4.91),z+r(.09,4.42));
            lump(q,V(.42,.26,.47)*r(.35f,1.43f),0xb39873,Granite,6,3);
        }
    }
    for(float z:{-2.f,4.f,11.f}){
        V p=on_ground(-90.f,z);
        for(int j=0;j<7;j++){
            box(p+Y*(j*.067f),{3.14,.052,.764},0x8a8778,Sheet);
            p+=V(.071f,.009f,.012f);
        }
    }
    // Rough channel edging falls away into the lot in short interrupted runs.
    for(int i=0;i<35;i++){
        float x=-87.2f+i*.766f;
        float z=52.46f-.348f*(i*.766f);
        if(i>10 && i<20)continue;
        V a=on_ground(x,z);
        if(i%4==0)scrub(a.x,a.z,.254f);
        if(i%5==0)continue;
        frame(a,V(.32f,0,.947418f));
        box({0,.024f,0},{.716f,.117,.263f},i%4==1?0x8e7b6b:0xa49b84,Cement);
        frame();
    }
    // Short off-white service strips around the footprints hold cable poles.
    for(float z:{-28.4f,-9.4f,7.f,23.3f}){
        V foot=on_ground(-66.4f,z);
        rod(foot,foot+Y*6.35f,.084f,0x68533b,Timber,8,.69f);
        hit(foot+Y*2.4f,{.169,4.8,.169});
        box(foot+Y*6.26f,{1.29,.08,.12},0x654833,Timber);
        for(float v:{-.47f,.08f,.47f}){
            V top=foot+V(v,6.29f,0);
            drum(top,.052f,.131f,cream,Enamel,.79f,6);
            if(z<23.f){
                float next=z< -20?-9.4f:z<0?7.f:23.3f;
                cable(top+Y*.129f,on_ground(-66.4f,next)+V(v,6.42f,0),.88f,.016f,wire,12);
            }
        }
    }
}
