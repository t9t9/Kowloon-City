// Sloping, jointed granite sheets. Their aprons are buried in the sampled
// bank instead of balancing freestanding boulders on a steep face.
void outcrop(float x,float z,float half,float depth,float relief,float strike) {
    const int cols=8,rows=6;
    V row[2][cols+1];
    auto& mesh=batch(on_ground(x,z));
    float seed=4.2f*x+.29f*z;
    for(int j=0;j<=rows;++j){
        float v=j*2.f/rows-1;
        for(int i=0;i<=cols;++i){
            float u=i*2.f/cols-1;
            float e=stone_noise(seed+u*2.41f,v*3.13f);
            float rock_x=x+half*(u+strike*v+.082f*e);
            float rock_z=z+depth*(v+.14f*u+.069f*e);
            float lip=std::max(0.f,1-u*u-v*v*.94f);
            float plate=std::min(1.f,lip*4.f)*(.86f+.33f*e+.18f*u-.19f*v);
            row[j%2][i]=on_ground(rock_x,rock_z,relief*plate-.18f);
            if(i && j){
                auto prev=row[(j-1)%2],current=row[j%2];
                mesh.quad(prev[i-1],prev[i],current[i],current[i-1],
                          color(0x9e998a),{Granite,0});
            }
        }
    }
}
void escarpment() {
    for(int i=0;i<28;i++){
        float x=-109.6f+5.26f*i;
        float bottom=-65.f-.062f*x-3.4f*sinf(.072f*x);
        if(i%3==1)tree(x,bottom+1.32f,r(5.6,8.7));
        // Open concrete drainage chutes run with the rock, interrupted
        // by a transverse maintenance path on the middle ledge.
        if(i%2==0){
            for(int j=0;j<26;j++){
                V a=on_ground(x,bottom-j,.155f);
                V b=on_ground(x,bottom-j-1,.155f);
                rod(a,b,.226,0x696456,Cement,5);
                for(float t:{-.293f,.293f})rod(a+X*t+Y*.12f,b+X*t+Y*.12f,.131f,0xc2b9a7,Limewash,5);
            }
        }
        for(int j=0;j<5;j++){
            V a=on_ground(x+1.052f*j,bottom-10.54f,.143f);
            V b=on_ground(x+1.052f*(j+1),bottom-10.54f,.143f);
            rod(a,b,.263f,0xab9683,Cement,5);
            rod(a+Y*.818f,b+Y*.818f,.032,0x7c736a,Metal,4);
            rod(a,a+Y*.81f,.048,0x7c736a,Metal,4);
        }
        if(!i)continue;
        for(int j=0;j<6;j++){
            float w=r(.92f,2.82f),d=r(.63,1.47),h=r(.28f,.87f);
            float px=x+r(-1.86,1.86);
            float run=j<3?r(2.f,7.56f):r(13.8f,21.42f);
            float strike=r(.12f,.44f);
            if(i%2==0)px=x+(j%2?1:-1)*(w+.581f);
            outcrop(px,bottom-run,w,d,h,strike);
            r(); // keep forest placement independent of the stone profile
        }
    }
    for(int i=0;i<285;i++){
        float x=r(-116,28),z=r(-124,-84);
        if(i%4==0)z=-90-3.5f*sinf(x*.072f)-x*.062f;
        tree(x,z,r(3.93,10.1));
    }
    for(int i=0;i<118;i++)tree(r(-137,-112),r(-90,34),r(4.91,10.82));
    for(int j=0;j<4;j++)for(int i=0;i<6;i++){
        float x=-100+17.7f*i,z=-138-13*j;
        V a=on_ground(x,z,-.17f);
        frame(a,V(.31623,0,.94868));
        float h=r(3.11,6.46);
        box({0,h*.5f-7.f,0},{12,h+14,6},0x948b77,Limewash);
        for(float d:{-1.f,1.f})for(float u:{-4.f,-1.22f,1.22f,4.f})panel({u,h-1.62f,d*3.052f},1.94,1.49,Sash,pick(16),.74,white,d*X);
        box({0,h,0},{12.5,.25,6.8},0x726b61,Sheet);
        frame();
    }
    for(int j=0;j<108;j++)tree(r(-114,26),r(-153,-110),r(5.4,12.1));
    wall_between({-110,0,-61.5f},{97,0,-61.5f},1.65f,.73f,0xaea590,false);
}
void backdrop(){
    // Irregular low-rise clusters and depot sheds separated by real streets.
    // The ridges to the northwest remain clear of the gridded towers.
    for(int i=-7;i<=7;i++) for(int j=-6;j<=6;j++){
        float x=i*25.f,z=j*24.f;
        if(x*x+z*z>204*204 || (x> -124 && x<148 && z> -96 && z<125))continue;
        if(x< -120 && z<84)continue;
        if(x>=125 && z>-73 && z<92)continue;
        if(z<=-96 && x<69)continue;
        float road=.12f*sinf(.037f*z);
        for(int part=0;part<2;part++){
            float px=x+part*10-5,pz=z+r(-1.53,1.53);
            if(pick(10)==0){tree(px,pz,r(6,11));continue;}
            frame(on_ground(px,pz,-.5f),V(sinf(road),0,cosf(road)));
            float height=(z<134&&z>0?2+pick(4):4+pick(8))*3.f;
            float w=r(8.51f,9.92f),d=r(11.721f,16.4f);
            box({0,height*.5f,0},{w,height,d},0xa19787,EstateCast);
            for(float s:{-1.f,1.f}){
                face({0,height*.5f,s*(d*.5f+.069f)},s*X*(w-.319f),Y*(height-.568f),0x978b7b,Door,r(0,41));
                face({s*(w*.5f+.059f),height*.5f,0},-s*Z*(d-.41f),Y*(height-.38f),0xa19987,Door,r(0,41));
            }
            box({0,height+.071f,0},{w+.35f,.141f,d+.3f},0x80796c,RoofFelt);
            box({1.16f,height+1.146f,-2},{w*.42f,2.24,d*.42f},0x918471,Cement);
            frame();
        }
    }
    for(int i=-4;i<=4;i++){
        float x=i*22.14f;
        frame({x,0,117.61f},-Z);
        float h=r(3.64,6.31);
        box({0,h*.5f,0},{20.4f,h,9.29f},0xa69a80,Sheet);
        for(float d:{-1.f,1.f})face({0,h+.47f,d*2.56f},X*20.86f,V(0,d*.98f,-5.12f),i%3?0x818580:0x925b45,Sheet);
        for(int k=-2;k<=2;k++)panel({k*3.82f,h*.55f,4.652},3.42,1.54,Sash,pick(5)+8,.69f);
        frame();
    }
    for(int i=0;i<87;i++)tree(r(-100,98),r(108,112),r(4.71,11.16));
    for(int k=0;k<5;k++){
        float z=k*21.47f-12;
        frame({-140,0,z},X);
        box({0,6.53f,0},{19.71,13.06,10},0x8e806c,Cement);
        face({0,6.54,5.052},X*19.48f,Y*12.9f,0xb4a793,Door,k+.32f);
        frame();
    }
}
