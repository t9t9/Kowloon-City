// Raised stair enclosures, laundry terraces and parapet walls are property
// specific. Local coordinates are centred on a roof and use +Z as its front.
void crown(V center,float W,float D,int key){
    ++headhouses;
    frame(center);
    float w=W*.5f,d=D*.5f;
    RGB coping=choose({0xc0b9a7,0xadad9e,0x888577,0x9a9586});
    RGB paint=choose({0x5f776e,0x917968,0x9ea9a4,0x967965,0xb3a88e});
    box({0,.048,0},{W-.015f,.1f,D-.015f},0x848277,RoofFelt);
    for(float s:{1.f,-1.f}){
        float h=r(.31,.78);
        box({0,h*.5f,s*(d-.119f)},{W-.05f,h,.188},coping,Limewash);
        box({s*(w-.116f),h*.5f,0},{.168,h,D-.205f},coping,Limewash);
        box({0,h,s*(d-.119f)},{W-.037f,.079,.254},coping,Cement);
        box({s*(w-.116f),h,0},{.255,.071,D-.238f},coping,Cement);
    }
    float s=(key&1)?1.f:-1.f;
    float height=r(2.09,3.27),width=std::min(r(2.7,4.35),W*.54f),deep=std::min(r(3.12,5.15),D*.57f);
    V c={s*(w-width*.5f-.51f),.112f,(key%3-1)*(.73f*d-deep*.5f)};
    if(key%3==1){
        shack(c,width,deep,height,paint,key);
    } else {
        box(c+Y*height*.5f,{width,height,deep},coping,Limewash);
        box(c+Y*(height+.03f),{width+.283f,.17f,deep+.27f},0x676863,RoofFelt);
        for(float side:{-1.f,1.f}){
            box(c+Y*(height+.173f)+Z*side*deep*.5f,{width,.262,.129},coping,Limewash);
            V p=c+Z*side*(deep*.5f+.013f)+Y*1.46f;
            panel(p,width*.641f,1.037f,Sash,pick(5)?12+pick(4):pick(11),.56f,white,X*side);
            for(int n=-2;n<=2;n++)box(p+X*(n*width*.158f),{.046,1.143,.115},iron,Band);
            box(p-Y*.586f,{width*.716f,.086,.287},iron,Band);
            V e=c+X*side*(width*.5f+.02f);
            box(e+Y*1.017f,{.088,2.03,.914},paint,Sheet);
            for(int k=0;k<8;k++)box(e+V(.06f*side,.863f+.122f*k,0),{.05,.036,.71},iron,Band);
        }
        V ladder=c+V(-width*.415f,0,deep*.5f+.255f);
        tier=1;
        for(float i:{-.196f,.196f})rod(ladder+X*i,ladder+X*i+Y*(height+.41f),.024,iron,Metal,5);
        for(float i=.22f;i<height+.36f;i+=.303f)
            rod(ladder+V(-.196,i,0),ladder+V(.196,i,0),.019f,iron,Metal,4);
        tier=0;
    }
    V aerial=c+V(.392f*width*s,height+.14f,-.336f*deep);
    float mast=r(2.5,6.1);
    antenna(aerial,mast);
    // A second, rotated aerial and a criss-cross of real guy ropes.
    frame(center+aerial,X);
    for(int n=0;n<3;n++) {
        V p=Y*(mast-1.12f-.29f*n);
        rod(p-X*.181f,p+X*1.41f,.014f,tin,Metal,5);
        for(int j=0;j<4;j++)
            rod(p+X*(.39f*j)-Z*.151f,p+X*(.39f*j)+Z*.151f,.009f,tin,Metal,3);
    }
    frame(center);
    for(float j:{-1.f,1.f})rod(aerial+Y*(mast*.68f),c+V(-.39f*width*s,height+.157f,j*deep*.43f),.009f,wire,Metal,3);
    if(key%4==0 || key%4==3){
        V pad=c+Y*(height+.23f);
        box(pad,{1.847,.22,1.79},coping,Cement);
        tank(pad+Y*.12f,r(.55,.826),false);
    } else {
        V vent=c+Y*(height+.17f)-X*s*.41f;
        for(int i=0;i<2;i++){
            V q=vent+Z*i*.714f;
            drum(q,.195f,.726f,0x9c9c8d,Band,1,9);
            drum(q+Y*.71f,.234f,.169f,iron,Metal,.35f,9);
        }
    }
    V other={-s*w*.526f,.105f,-d*.317f};
    if(key%3==2 && W>5.9f) {
        ++headhouses;
        shack(other,W*.318f,deep*.82f,height*.72f,0x8d9c99,key+3);
        box(other+Y*(height*.72f+.28f),{.86,.31,.92},iron,Metal);
    }else if(key%5==2){
        tank(other,.77f,false);
    }else{
        box(other+Y*.169f,{W*.291f,.32f,1.891f},0x787668,Cement);
        box(other+Y*.343f,{W*.267f,.056,1.767f},0x314746,Enamel);
        for(int i=-3;i<=3;++i)box(other+V(0,.39f,.23f*i),{W*.286f,.044f,.038f},iron,Metal);
    }
    tier=1;
    // On long narrow decks the opposite edge stays clear for the washing.
    for(float i:{.1f,.34f}) {
        V a=V(-w+.19f,i+.128f,d-.37f);
        rod(a,a+X*(W-.38f),.048f,0x796653,Metal);
        rod(a,a-Z*(D-.72f),.05f,0x877c68,Metal);
    }
    for(float i:{-1.f,1.f}){
        V a={i*(w-.59f),.196f,d-.626f};
        rod(a,a+Y*2.528f,.044f,iron,Metal,6);
    }
    V start={.59f-w,2.65f,d-.62f},end={w-.59f,2.65f,d-.62f};
    cable(start,end,.23f,.014f);
    cable(start-Y*.12f,end-Y*.16f,.47f,.012f);
    if(key%2)drying_rack((start+end)*.5f-Y*.231f,W*.55f,tin);
    cable(aerial+Y*(mast*.426f),start+Y*.02f,.687f,.014f);
    tier=0;
    frame();
}

// Canvas cot with crossing tubular legs, a raised headrest and red webbing.
void cot(V p,float mirror){
    const V d=V(.294f*mirror,0,.956f),side=Y.cross(d);
    auto q=[&](float a,float y,float b){return p+d*a+Y*y+side*b;};
    for(float s:{-.338f,.338f}){
        for(float z:{-.381f,.381f}){
            rod(q(z-.384f,.02f,s),q(z+.316f,.437f,s),.021f,steel,Gilt,8);
            rod(q(z+.351f,.02f,s),q(z-.287f,.437f,s),.02f,steel,Gilt,8);
            rod(q(z,.244f,s),q(z,.244f,s+.019f),.032f,iron,Gilt,8,1,true);
        }
        rod(q(-1.016f,.439f,s),q(.611f,.439f,s),.022f,steel,Gilt,8);
        rod(q(.61f,.439f,s),q(.963f,.738f,s),.022f,steel,Gilt,8);
    }
    for(int i=0;i<28;++i){
        float t=(i+.5f)/28;
        RGB c=i%7<2?0xe2c498:0xb84432;
        face(q(-1.01f+1.62f*t,.451f,0),side*.662f,-d*.057f,c,Rag);
    }
    for(int i=0;i<9;i++){
        float t=(i+.5f)/9;
        face(q(.609f+.354f*t,.455f+.296f*t,0),side*.659f,-d*.041f-Y*.034f,i%3?0xa54431:cream,Rag);
    }
    for(float i:{-1.f,-.756f,.611f,.955f}){
        float h=i>.9f?.732f:(i<-.8f||i>0?.437f:.022f);
        rod(q(i,h,-.362f),q(i,h,.362f),.021f,steel,Gilt,9);
    }
    garment(q(-.615f,.466f,-.339f),.419f,.388f,0x95322a,false);
    hit(p+Y*.27f,{1.076f,.545f,2.037f});
}
