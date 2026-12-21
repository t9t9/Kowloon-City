// The city axes stay unchanged. -X is the cleared lot, -Z the hillside,
// +X the new estates and +Z the recreation ground.
int slabs=0, tree_count=0, walks=0;
static float ease(float from,float to,float v){
    const float t=std::clamp((v-from)/(to-from),0.f,1.f);
    return t*t*(3-2*t);
}
static float mound(float x,float z,float cx,float cz,float width,float depth){
    float u=(x-cx)/width,v=(z-cz)/depth;
    float k=std::max(0.f,1.f-u*u-v*v);
    return k*k;
}
#include "geology.inl"
gamegpt::HeightField field;
struct Heap{float x,z,w,d,h;};
static constexpr Heap banks[]={
    {-70,12,12,4,1.18},{-88,-4,14,7,1.74},{-96,25,9,8,.89},
    {-71,51,5,4,.65},{-55,66,11,5,1.13},{-80,76,18,7,1.28},
    {-37,54,6,2.5,.44},{-106,52,4,21,.87},{-94,85,12,15,1.9},
    {-31,78,7,4,.67},{-61,-13,3,6,.78},{-15,89,5,6,.66}
};
float earth(float x,float z) const {
    float west=ease(-56,-63,x), south=ease(38,46,z);
    float h=0.f;
    if(x< -18 && z> -33 && z<108){
        float fade=std::max(west,south)*ease(-33,-25,z)*ease(-18,-31,x)*ease(108,94,z);
        float wave=.063f*sinf(x*.39f+z*.27f)+.087f*cosf(z*.26f-.21f*x)+.024f*sinf(x*1.09f+z*.47f);
        float run=z-(.7f*x+86.f);
        float dip=-.096f*expf(-run*run*.049f);
        float deposits=0.f;
        for(auto &b:banks)deposits+=mound(x,z,b.x,b.z,b.w,b.d)*b.h;
        fade*=ease(-64.f,-67.7f,x);
        if(z>38)fade=std::max(fade,south*ease(-18,-31,x)*ease(108,94,z)*ease(47.f,52.f,z));
        h+=fade*(wave+dip+deposits*(1+.19f*cosf(x*1.52f)*sinf(z*1.31f)));
    }
    // Keep the recreation area level at the running surface. Small islands of
    // turf rise between the circuits. The north side is an excavated rock cut.
    if(z>38 && x>=-18 && x<46) {
        h+=1.39f*mound(x,z,24,71,7,4)+.65f*mound(x,z,4,82,5,3);
        h+=.67f*mound(x,z,39,53,4,7)+.67f*mound(x,z,-12,58,5,9);
    }
    const float offset=-z-65.f-.062f*x-3.4f*sinf(.072f*x);
    float exposed=ease(66,13,x)*ease(-145,-105,x);
    float cut=ease(0,24,offset);
    float bench=ease(0,9,offset)*9.f+ease(11.7f,22.8f,offset)*11.f;
    float ribs=1.47f*stone_noise(.21f*x+.04f*z,z*.13f)+.62f*stone_noise(.64f*x,.47f*z)
               +.31f*stone_noise(x*1.07f,z*.83f);
    float seams=stone_noise(x*.79f+z*.387f,z*.54f)+.48f*stone_noise(x*1.28f,z*1.03f);
    float ledge=ease(0,4,offset)*ease(10.4f,8.4f,offset)+ease(11,15,offset)*ease(25,21,offset);
    h+=exposed*ledge*(.652f*seams+1.52f*stone_noise(x*.33f,z*.203f));
    h+=exposed*(bench+cut*(ribs+2.1f*cosf(x*.21f)+3.28f*sinf(x*.115f)));
    float hillside=ease(-92,-144,z)*ease(135,32,x);
    h+=hillside*(16.3f+8.f*cosf(z*.06f)*cosf(x*.083f)+ribs*.47f);
    h+=ease(-114,-168,x)*ease(98,-26,z)*(18+7.4f*sinf(z*.056f)+ribs*.63f);
    if(z> -35 && z<102 && x< -43){
        float rim=ease(-43,-70,x)*ease(-29,-17,z)*ease(102,93,z);
        h+=rim*(.072f*stone_noise(x*.48f,z*.52f)+.031f*stone_noise(x*.89f,z*.86f));
    }
    return h+massif(x,z);
}

float grade(float x,float z) const {return field.sample(x,z);}
V on_ground(float x,float z,float dy=0.f) const {return V(x,grade(x,z)+dy,z);}
void terrain(){
    auto axis=[](int a,int b,bool longitudinal){
        std::vector<float> values;
        for(int i=a-396;i<a-216;i+=6)values.push_back(float(i));
        for(int i=a-216;i<a;i+=2)values.push_back(float(i));
        for(int i=a;i<b;i++){
            values.push_back(float(i));
            // Half-metre spacing at the escarpment, lot, park and track.
            if(longitudinal?(i< -56 || i>=38):(i< -56 || (i>=-20 && i<46)))values.push_back(i+.5f);
        }
        for(int i=b;i<b+216;i+=2)values.push_back(float(i));
        for(int i=b+216;i<=b+396;i+=6)values.push_back(float(i));
        return values;
    };
    const auto xs=axis(-122,108,false),zs=axis(-114,112,true);
    // Grade the loop before generating either ground mesh. Keep an extra
    // grid diagonal level under the kerbs, then blend into the grass banks.
    park_loop(true);
    field.reset(xs,zs,[this](float x,float z){
        float h=earth(x,z);
        if(h==0.f || x< -3 || x>43 || z<52 || z>100)return h;
        float clearance=2.3f;
        for(const auto& a:path_margin){
            clearance=std::min(clearance,UV(x,z).distance_to(a.center)-a.radius);
            if(clearance<=.86f)return 0.f;
        }
        return h*ease(.86f,2.3f,clearance);
    });
    path_margin.clear();
    const int stride=int(xs.size()),rows=int(zs.size());
    std::vector<V> p(stride*rows),normals(p.size());
    for(int j=0;j<rows;j++)for(int i=0;i<stride;i++) {
        p[j*stride+i]=field.vertex(i,j);
        normals[j*stride+i]=field.normal(i,j);
    }
    for(int j=0;j<rows-1;j++)for(int i=0;i<stride-1;i++){
        int k=j*stride+i;
        float x=xs[i],z=zs[j];
        if(x>=-56 && x<66 && z>=-38 && z<38)continue;
        bool active=x>=-117&&x<105&&z>=-73&&z<110;
        Mat m=Yard;RGB hue=0x958872;
        if(z>=38 && x>=-18 && z<107 && x<92){m=Turf;hue=0xc3a76b;}
        if(x< -18 && z>=-33 && z<108){m=Loam;hue=0xc49969;}
        if(z<=-62 && p[k].y>.03f && x<70){
            m=Granite;hue=0xb69d7a;
        }
        if((p[k].y>24.f||z< -94||x< -120||x*x+z*z>181*181) && (x<=-112||z< -62||x>95||z>=105)){
            m=Ridgetop;hue=0x475739;
        }
        gamegpt::height_patch(batch(p[k]),{p[k],p[k+1],p[k+stride+1],p[k+stride]},
             {normals[k],normals[k+1],normals[k+stride+1],normals[k+stride]},
             color(hue),{float(m),0},active?&ground_faces:nullptr);
    }
}
#include "commons.inl"
#include "groundcover.inl"
#include "foothills.inl"
#include "housing.inl"
#include "recreation.inl"
#include "clearance.inl"
#include "motors.inl"
#include "outskirts.inl"

void landscape(){
    surroundings=true;
    frame();
    terrain();
    rng.seed(19670119);
    housing();
    rng.seed(19760409);
    recreation();
    rng.seed(19831017);
    clearance();
    rng.seed(19830511);
    mobility();
    finish_land();
    wildland();
    frame();
    // Contain the player at the physical edges of the district.
    for(float z:{-62.f,105.f})hit({-6,3,z},{212,12,.35});
    for(float x:{-110.f,97.f})hit({x,3,21.5},{.35,12,168});
    surroundings=false;
}
