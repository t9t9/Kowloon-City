// Repeating domestic details. +Z faces the street, +Y is up. All coordinates
// in this pass are in metres, including the setbacks of the opening reveals.
void window_unit(V p, RGB paint, bool fan){
    ++compressors;
    const int restore=tier;
    tier=1;
    box(p,{.769,.494,.528},paint,Band);
    V c=p+V(-.082,.009,.274);
    box(c,{.506,.4,.03},0x252a2b,Enamel);
    for(float s:{-.284f,.284f}){
        V b=p+V(s,-.265,.244);
        box(b-Z*.258,{.042,.049,.584},iron,Metal);
        rod(b,b-V(0,.344,.516),.022f,rust,Metal,4);
    }
    tier=2;
    if(fan){
        c+=Z*.025f;
        rod(c,c+Z*.032f,.057f,0x969789,Metal,9,1,true);
        for(int i=0;i<6;i++){
            float theta=i*tau/6;
            V d=X*cosf(theta)+Y*sinf(theta), t=Z.cross(d);
            face(c+Z*.012f+d*.103f,d*.146f,t*.065f+d*.026f,0x727774,Band);
        }
        for(float radius:{.091f,.126f,.169f,.187f}) {
            V last=c+X*radius+Z*.048f;
            for(int i=1;i<=14;i++) {
                float a=tau*i/14;
                V q=c+(X*cosf(a)+Y*sinf(a))*radius+Z*.048f;
                rod(last,q,.0059f,paint,Metal,4);last=q;
            }
        }
        for(float s:{-.1f,.1f})box(c+V(s,0,.05),{.012,.371,.012},paint,Metal);
    }else{
        for(int i=-5;i<=5;++i)box(c+V(0,i*.034f,.022f),{.518,.013,.039},paint,Band);
    }
    for(int i=0;i<7;i++) box(p+V(.251,.121f-.024f*i,.272f),{.131,.01,.012},iron,Metal);
    box(p+V(.25,-.076,.272),{.1,.043,.02},pick(2)?0x6b8791:0xb45439,Enamel);
    cable(p+V(.367,-.05,.126),p+V(.508,-.314,-.35),.29f,.014,wire,6);
    tier=restore;
}

void drying_rack(V origin_c,float width,RGB finish){
    ++washloads;
    int keep=tier;
    tier=1;
    V a=origin_c-X*width*.5f, b=origin_c+X*width*.5f;
    rod(a,b,.021f,finish,Metal,5);
    for(V p:{a,b}){
        rod(p,p-Z*.35f,.024f,iron,Metal,4);
        rod(p,p-Z*.32f-Y*.27f,.014f,iron,Metal,4);
    }
    float last=.11f;
    while(last<width-.38f){
        int shape=pick(6);
        bool shirt=shape<3, pants=shape==3;
        float w=std::min(width-last-.016f,r(.351,.572)),h=pants?r(.83,1.09):r(.51,.895);
        RGB dye=choose({0xe4e2cd,0xf4e8d8,0xe1dfd5,0xfff1e7,0xa6c0c4,0xa84e38,0x577e8f,0x363d47,
                        0x7c899c,0xc38d93,0xe5ac4c,0x446365,0x383f58,0xf3edd9,0xbc675a});
        if(pants)dye=choose({0x4a5e6b,0x393c4b,0x706b6c,0x595870});
        float stagger=r(.008,.08);
        V top=a+X*(last+w*.5f)+Z*.012f;
        float swing=r(-.121,.121),air=r(-.113,.179);
        bool stripe=shape==4||pick(7)==0;
        drape(top,w,h,dye,shirt?Cut::Shirt:(pants?Cut::Trousers:Cut::Towel),
              stripe,swing*.74f,air*.73f+stagger*.44f);
        tier=2;
        for(float s:{-.29f,.29f}) {
            V peg=top+X*w*s+Z*.02f;
            rod(peg+Y*.036f,peg-Y*.077f,.012f,0xa78652,Timber,4);
        }
        tier=1;
        last+=w+r(.024,.197);
    }
    tier=keep;
}

void planter(V p, float width) {
    int keep=tier;tier=1;
    const RGB clay=choose({0xb3603b,0x9b795b,0x446f60,0x90513b});
    box(p+Y*.075f,{width,.15,.212},clay,Redpaint);
    box(p+Y*.153f,{width-.018f,.012,.194},0x49301d,Timber);
    for(float s:{-1.f,1.f}){
        box(p+V(0,.159f,.106f*s),{width+.026f,.04,.022},clay,Redpaint);
        box(p+V(width*s*.5f,.159f,0),{.023,.04,.212},clay,Redpaint);
        V foot=p+X*(width*.36f*s);
        box(foot+V(0,.021,.114),{.031,.048,.018},iron,Band);
        box(foot+V(0,.001,.006),{.031,.016,.237},iron,Band);
    }
    // Preserve the facade's layout stream. Secondary leaves inherit each
    // shoot's dimensions rather than consuming additional random draws.
    for(int i=0;i<8;++i) {
        const V base=p+V((i-3.5f+r(-.36,.36))*width*.115f,.155,r(-.064,.064));
        const V d=V(r(-.126,.126),r(.114,.283),r(-.013,.173));
        const RGB hue=choose({0x4a7639,0x418356,0x899b3f,0x476c32,0x668843});
        const float w=r(.028,.058);
        V top=base+d;
        rod(base,top,.0044f,0x637138,Enamel,4,.48);
        float phi=i*2.4f+d.x*3.9f;
        for(int j=0;j<5;j++){
            float a=phi+2.394f*j;
            V fwd=V(cosf(a),0,sinf(a));
            V start=base.lerp(top,.37f+.156f*j);
            float length=.086f+1.17f*w+.023f*sinf(a);
            float drop=.058f*(j-2)+.032f*cosf(i*3.f);
            V end=start+fwd*length+Y*drop;
            if(end.z<p.z-.073f)end.z=p.z-.073f;
            blade(start,end,Y.cross(fwd),Y*(.033f+.37f*w),w,j==4?0x86a74d:hue,4);
        }
        if(i%3==0) {
            V vine=base+d*.38f;
            V end=V(vine.x,p.y+.203f,p.z+.143f);
            rod(vine,end,.0048f,hue,Enamel,4);
            vine=end;
            for(int j=0;j<5+(i%4);++j) {
                V next=vine+V(.026f*sinf(phi+j*.81f),-.053f-.28f*w+.012f*sinf(2.6f*j+phi),.012f+.022f*cosf(phi+j));
                rod(vine,next,.0032f,0x73843b,Enamel,4);
                float s=(j%2?1.f:-1.f);
                V tip=next+V(s*(.069f+.23f*w+.029f*sinf(j*3.7f+phi)),-.095f+.048f*sinf(j+phi),.037f+.025f*cosf(phi+j));
                blade(next,tip,X+.31f*Z*s,Z*(.02f+.015f*cosf(j+phi)),w*(.84f+.12f*cosf(j*1.7f+phi)),hue,5,.61f);
                vine=next;
            }
        }
    }
    tier=keep;
}

// A casement pivots about its jamb. Narrow side panes and transverse lintels
// cast shadows onto the interior instead of being part of the glass texture.
void casement(V p,float w,float h,RGB paint,int image,float intensity,bool open){
    int keep=tier;
    panel(p+Z*.014f,w,h,Sash,image,intensity);
    reveal(p+Z*.146f,w+.046f,h+.038f,.142f,paint,Band,.01f);
    box(p+V(0,-h*.5f-.05f,.11),{w+.198f,.105,.326},paint,Band);
    tier=1;
    float head=.31f*h;
    for(float t:{-.5f,.5f}){
        box(p+V(t*w,0,.137),{.048f,h+.071f,.063f},paint,Band);
    }
    box(p+V(0,head,.149),{w,.038,.059},paint,Band);
    box(p+V(0,h*.5f+.019f,.121),{w+.095f,.071,.144},paint,Band);
    int panes=std::clamp(int(w/.57f),2,6);
    for(int i=1;i<panes;++i) box(p+V(w*(i/float(panes)-.5f),0,.13),{.031f,h,.052f},paint,Band);
    if(open){
        float s=pick(2)?1.f:-1.f, angle=r(.48f,1.28f);
        V q=p+V(s*w*.5f,.5f*(head-h*.5f),.173);
        V d=(-s*X*cosf(angle)+Z*sinf(angle))*(w/panes);
        float a=(head+h*.5f)*.5f;
        for(float k:{-1.f,1.f})rod(q+k*Y*a,q+d+k*Y*a,.023f,paint,Band,4);
        for(V b:{q,q+d})rod(b+Y*a,b-Y*a,.026f,paint,Band,4);
        V center=q+d*.5f;
        for(float k:{-1.f,1.f})face(center,k*d,Y*(a*1.93f),0x637c7e,Sash,.035f,{.769f,.76f},{.18f,.208f});
    }
    tier=keep;
}
