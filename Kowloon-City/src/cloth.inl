// One connected grid per garment. Rows follow the cut so the shoulder,
// sleeve and trouser edges can bend without welding across open air.
enum class Cut { Towel, Shirt, Trousers };
std::map<std::array<int,4>,gamegpt::ClothSurface> cloth;
void drape(V p,float w,float h,RGB dye,Cut cut,bool striped,float lean,float billow,V incline={}) {
    const V q=at(p);
    const float tile=surroundings?27.f:16.f;
    auto& m=cloth[{tier,int(floorf(q.x/tile)),int(floorf(q.y/tile)),int(floorf(q.z/tile))}];
    const float seed=fmodf(fabsf(q.x*7.37f+q.y*1.79f+q.z*6.58f),tau);
    const UV params{atan2f(F.x,F.z),seed+(striped?8.f:0.f)+16.f*int(cut)};
    const bool shirt=cut==Cut::Shirt, pants=cut==Cut::Trousers;
    const C tint=color(dye);
    const float peak=sinf(seed*1.43f);
    // Closely spaced rows at the yoke, armhole, cuffs and folded hem.
    constexpr float drop[]={0,.049f,.119f,.209f,.31f,.369f,.482f,.617f,.763f,.89f,.965f,1};
    constexpr float torso[]={.405f,.433f,.458f,.469f,.452f,.441f,.434f,.441f,.451f,.463f,.47f,.471f};
    constexpr float sleeve[]={.55f,.589f,.626f,.654f,.667f};
    constexpr float cuff[]={.144f,.172f,.205f,.244f,.273f};
    constexpr int body=10;
    const int half=shirt?14:body;
    auto point=[&](int j,int i,int leg){
        const float t=drop[i], side=j<0?-1.f:1.f;
        float s=float(j)/body, u=s*.5f, v=t;
        if(shirt){
            float shoulder=std::min(1.f,fabsf(s));
            float neck=(.066f+.012f*peak)*expf(-s*s*12.f);
            float slope=std::max(0.f,(shoulder-.71f)/.29f);
            v+=(neck+.044f*slope*slope)*expf(-6.5f*t);
            u=torso[i]*s;
            if(std::abs(j)>body){
                float tip=(std::abs(j)-body)/float(half-body);
                u=side*(torso[i]+tip*(sleeve[i]-torso[i]));
                v+=(cuff[i]-v)*tip;
            }
        } else if(pants){
            float fork=1.f-expf(-std::max(t-.31f,0.f)*16.f);
            u*=.92f+.074f*sinf(std::min(t*6.4f,3.14f))-.022f*t;
            u+=leg*fork*(.038f+.045f*t)*(1.-fabsf(s)*.78f);
            v+=.012f*t*leg*peak;
        } else {
            // A towel sags between the pegs and curls a little at each edge.
            v+=(.018f+.006f*peak)*(.5f+.5f*cosf(s*4.9f))*expf(-3.6f*t);
            u*=.983f+.018f*t;
        }
        float x=u*w;
        float free=std::min(1.f,t*3.9f);
        float dx=fabsf(u)-.29f;
        float pin=expf(-90.f*dx*dx);
        float gather=(.23f+.77f*free)*(1.f-pin*(1.f-free));
        float curl=sinf(4.4f*t+seed)*t;
        float wave=u*(16.f+1.65f*peak)+seed+.71f*curl+.47f*sinf(t*3.8f+u*5.2f+seed);
        float fold=.043f*sinf(wave)+.010f*sinf(wave*1.76f+seed+t*1.25f);
        fold+=.019f*sinf(28.f*u-5.f*t+seed)*expf(-3.8f*t);
        float z=w*fold*(.83f+.20f*t)*gather;
        float hem=w*(.033f*sinf(9.7f*u+seed)+.011f*cosf(wave*1.2f))*t*t;
        // The tangent to a sloping line only affects the top of the fabric.
        V delta=incline*(x*(1.f-t)*(1.f-t));
        delta.x+=x+lean*t*(.45f+.55f*t)+.012f*curl;
        delta.y+=-h*v+hem-.009f;
        delta.z+=z+billow*t*t+.017f*t*sinf(seed+u*3.1f)+.012f;
        return m.point(at(p+delta),{.5f+.5f*j/half,t},params,tint);
    };
    // Two strips share the centre column down to the crotch. Beyond it
    // the inner leg edges have independent positions and shading.
    int prev[2][15]{};
    for(int i=0;i<int(std::size(drop));i++){
        int center=-1;
        const int width=shirt && i>4?body:half;
        for(int part=0;part<2;part++){
            int side=part?1:-1;
            int row[15];
            for(int k=0;k<=width;k++){
                if(k==0 && part && (!pants||i<=4))row[k]=center;
                else row[k]=point(k*side,i,pants && i>4?side:0);
                if(k==0 && !part)center=row[k];
                if(i>0 && k>0){
                    int l=part?k-1:k, r=part?k:k-1;
                    m.quad(prev[part][l],prev[part][r],row[r],row[l]);
                }
            }
            std::copy_n(row,width+1,prev[part]);
        }
    }
}

void garment(V p,float w,float h,RGB dye,bool shirt,V incline={}){
    float phase=p.x*11.1f+p.z*3.1f;
    drape(p,w,h,dye,shirt?Cut::Shirt:Cut::Towel,sinf(phase*7.2f)>.43f,
          .044f*sinf(phase),.083f*cosf(phase),incline);
    for(float s:{-.29f,.29f}){
        V peg=p+(X+incline)*(s*w)+Z*.02f;
        rod(peg+Y*.024f,peg-Y*.059f,.012,0xb08f63,Timber,5);
    }
}
