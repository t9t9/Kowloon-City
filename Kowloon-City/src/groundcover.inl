// Low vegetation belongs to the terrain, not the walking surface. Store the
// footprints of the swept paths so that their edges stay clear at bends.
struct Clearance { UV center; float radius; };
std::vector<Clearance> path_margin;
bool verge(float x,float z,float clearance) const {
    if((x>=45.6f && x<=84 && z>42.5f && z<75.9f) || (x>=-18 && z<40.2f))return false;
    UV p(x,z);
    if(p.distance_squared_to(UV(9.37f,53.67f))<(7.79f+clearance)*(7.79f+clearance))return false;
    for(const auto &a:path_margin) {
        float r=a.radius+clearance;
        if(p.distance_squared_to(a.center)<r*r)return false;
    }
    return true;
}
void bush(float x,float z,float height,int count,int lod){
    auto base=on_ground(x,z,-.042f);
    float phase=r(0,tau);
    RGB c=choose({0x738f48,0x698448,0x7a8748,0x68854a,0x7b9553,0x678267});
    for(int i=0;i<count;i++){
        float a=i*2.39996f+phase;
        V along(cosf(a),0,sinf(a));
        V up=(along*r(.28f,.93f)+Y*r(.45f,1.18f))*height;
        spray(base,up,height*r(.75,1.39),r(-1.5f,1.5f),pick(4)+4,c,r(.69f,.944f),lod);
    }
}
void wildland(){
    rng.seed(814522);
    // Pockets of regrowth in the earthworks, avoiding the drainage channels.
    for(int i=0;i<1710;i++){
        float x=r(-114,34),bottom=-65.f-.062f*x-3.4f*sinf(.072f*x);
        float run=r(1,37);
        float z=bottom-run;
        float channel=fabsf(remainderf(x+109.6f,10.52f));
        if(channel<.54f || fabsf(run-10.54f)<.734f)continue;
        float wet=stone_noise(x*.17f,z*.22f);
        if(run<20 && wet<.22f)continue;
        float h=run>21?r(1.27,3.92):r(.37,1.43);
        bush(x,z,h,run>21?5:4,0);
    }
    // Scattered canopy on the mountain slopes. Staggered sampling prevents a
    // uniform skyline and exposes granite on the steepest spurs.
    for(int j=-93;j<89;j++)for(int i=-89;i<90;i++){
        float x=i*3.55f+r(-1.75,1.75),z=j*3.55f+r(-1.75,1.75);
        float dist=x*x+z*z;
        if(dist>329*329 || dist<123*123)continue;
        if(dist<202*202 && !(z< -106 && x<25) && !(x< -125 && z<50))continue;
        float shade=stone_noise(.039f*x,.037f*z);
        if(shade<-.44 || grade(x,z)<10.f || (z>83 && pick(3)))continue;
        float slope_x=grade(x-2,z)-grade(x+2,z),slope_z=grade(x,z-2)-grade(x,z+2);
        if(slope_x*slope_x+slope_z*slope_z>17.6f)continue;
        float h=r(2.46f,6.22f)+.86f*shade;
        bush(x,z,h,3,0);
    }
    // Tufts and scattered brush on the cleared ground, leaving the worn lane.
    for(int i=0;i<620;i++) {
        float x=r(-108,-34),z=r(43,95);
        if(fabsf(z-.7f*x-86)<5.1f || !verge(x,z,.43f))continue;
        if(stone_noise(x*.18f,z*.21f)>.25f)bush(x,z,r(.21,.71),6,1);
    }
    for(int i=0;i<1350;i++) {
        float x=r(-17.5,43),z=r(43,101);
        float coverage=stone_noise(x*.15f,z*.12f);
        if(coverage<.1f || !verge(x,z,.65f))continue;
        if(coverage>.41f && pick(4))bush(x,z,r(.29,.89),6,1);
        for(int j=0;j<4;++j){
            float u=x+r(-.31,.31),v=z+r(-.31,.31);
            if(verge(u,v,.1f))scrub(u,v,r(.054f,.19f),7);
        }
    }
    for(auto p:{UV(-14,52),UV(-15,60),UV(-10,72),UV(-13,84),UV(38,52),UV(37,56),
                UV(22,71),UV(1,65),UV(28,54),UV(17,50),UV(17,97),UV(9,98),UV(21,92),UV(39,94)}) {
        for(int i=0;i<18;i++){
            float a=i*2.4f,d=r(.41f,1.44f);
            float x=p.x+d*cosf(a),z=p.y+d*sinf(a);
            if(verge(x,z,.33f))bush(x,z,r(.24,.684),6,0);
        }
    }
    tier=0;
}

