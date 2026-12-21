// Dressed shop windows along the two perimeter roads. Existing solid walls
// remain behind the glass. Local +Z always points towards the pavement.
void display_case(float x,float width,int key,float start) {
    float w=width-.22f;
    V p={x,0,start};
    int image=(key*7+1)%4;
    // Retain the four street-front tenants. Side streets also have noodle,
    // hardware, barber and jewellery shops; sign, glass and blade stay paired.
    const int tenant=image+((fabsf(F.x)>.9f && key%7<4)?4:0);
    const RGB paint[]={0x415c51,0x7d3528,0x336064,0x6c5940};
    RGB trim=paint[image];
    box(p+Y*1.281f,{w,2.562,.087},trim,Timber);
    panel(p+V(0,1.411,.051),w-.181f,2.063f,Display,tenant,.93f);
    box(p+V(0,.204,.104),{w,.334,.189},trim,Tile);
    box(p+V(0,.378,.169),{w+.051f,.071,.38},iron,Metal);
    box(p+V(0,2.34,.13),{w,.106,.324},trim,Metal);
    for(int i=0;i<5;i++){
        V a=p+X*((i-2)*(.25f*w-.025f));
        box(a+V(0,1.286,.139),{i==0||i==4?.106f:.048f,2.29,.088},trim,Metal);
    }
    for(float h:{.8f,2.012f})box(p+V(0,h,.138),{w,.037,.079},trim,Metal);
    if(key%2==0){
        const int cards[]={7,8,12,15,1,8,8,8};
        panel(p+V(w*.296f,1.55,.198),.407,.305,Label,cards[tenant],.26);
    }
    RGB hue=key%3?0xffc17d:0xc2ffed;
    float offset=(key%2)?-.024f:.06f;
    box(p+V(0,2.962,.282),{w+.09f,.742,.279},trim,Metal);
    panel(p+V(0,2.966,.429),w-.018f,.65,Board,shop_sign[tenant],.52);
    tube(p+V(offset,2.501,.455),1.06,hue,1.46f,3.81f);
    V awn=p+V(0,3.684,.028),slope={0,-.304f-.046f*image,.861f+.161f*image};
    face(awn+slope*.5f,X*width,-slope,trim,Sheet);
    face(awn+slope*.5f-Y*.013f,-X*width,-slope,tin,Canopy,1);
    box(awn+slope-Y*.063f,{width,.132,.045},trim,Metal);
    for(float s:{-.453f,.453f}) {
        rod(awn+X*s*w+slope,awn+X*s*w+V(0,-.91,.069),.018f,iron);
        rod(awn+X*s*w+slope,awn+X*s*w+V(0,.64,.12),.011f,iron);
    }
    if(key%3==0)projecting(p+V(-w*.42f,4.68f,.31f),shop_sign[tenant],
                            key%2?0xff3d26:0x62ebb4,2.36f);
    tier=2;
    for(int i=0;i<7;i++){
        V a=p+V((i-3)*w*.124f,.414f,.228);
        jar(a,.63f+.038f*((i+image)%4),i%2?0x66402a:0x856443);
    }
    tier=0;
}
void sidewalk() {
    for(float side:{-1.f,1.f}){
        for(float edge:{-1.f,1.f}){
            frame({7.9625f*side,0,26*edge},Z*edge);
            for(int n=0;n<3;n++){
                int id=(edge>0?3:9)+(side>0?2:5)+n;
                if(n==2 && side==edge)continue;
                display_case((n-1)*3.3583f,3.304f,id,.194f);
            }
            frame({21.48f*side,0,26*edge},Z*edge);
            for(int i=0;i<3;i++)if(i!=1||side<0)display_case((i-1)*3.64f,3.59f,11+(side>0?3:0)+i,.271f);
            frame({27*side,0,13.915f*edge},X*side);
            for(int i=0;i<6;i++)if(i%3!=2)display_case(i*4.f-10.f,3.98f,3+i+(edge>0?5:0),.268f);
        }
        // Broken ochre and white paint along the curb. Drain slots and lamp posts.
        frame({0,0,28.1f*side},Z*side);
        for(int j=-8;j<=8;j++) {
            float x=j*3.29f;
            box({x,.02,.713},{3.25,.021,.082},0xb09255,Redpaint);
            box({x,.035,.034},{3.251,.069,.155},0x999586,Cement);
            if(j%3==0){
                box({x,.018,.368},{.738,.025,.393},0x272928,Metal);
                for(int i=-6;i<=6;i++)box({x+i*.051f,.039,.365},{.021,.026,.375},iron,Metal);
            }
        }
        for(float x:{-10.18f,10.51f,18.3f}){
            V a={x,.05,.226};
            rod(a,a+Y*2.38f,.043f,0x8c3020,Redpaint,9);
            rod(a+Y*.413f,a+Y*.681f,.046f,cream,Enamel,9);
            box(a+Y*2.248f,{.69,.485,.083},iron,Metal);
            panel(a+V(0,2.248,.048),.645,.432,Label,11,.07f);
            box(a+Y*.104f,{.23,.214,.208},iron,Metal);
        }
        frame();
    }
}
// Light steel frames, makeshift roof panels and narrow work platforms. Placed
// over non-playable volumes or outside the parapet, never across the route.
void shack(V a,float w,float depth,float height,RGB paint,int id) {
    RGB edge=(id%2)?0x764533:0x3c5d5b;
    box(a+V(0,height*.5f,0),{w,height,depth},paint,Sheet);
    V z={0,.114f*(id%3-1),depth+.396f};
    V ridge=a+Y*(height+.19f);
    face(ridge,X*(w+.371f),-z,edge,Sheet);
    face(ridge-Y*.022f,-X*(w+.371f),-z,iron,Sheet);
    for(float s:{1.f,-1.f}){
        V q=a+V(0,height*.58f,s*(depth*.5f+.018f));
        panel(q,w*.76f,height*.537f,Glass,(id+(s>0?7:2))%16,(id%3)?.57f:1.62f,white,s*X);
        for(int i=-1;i<=1;i++)box(q+X*(i*.377f*w),{.056,height*.559f,.081},iron,Metal);
        box(q-Y*(.293f*height),{w*.84f,.079,.268},iron,Metal);
        box(ridge+z*(s*.5f),{w+.43f,.115,.066},iron,Metal);
        box(a+V(s*(w*.5f+.038f),height*.49f,.065f),{.091,height,.101},iron,Metal);
    }
    for(float x:{-.39f,0.f,.39f})rod(ridge+X*(w*x)-z*.51f,ridge+X*(w*x)+z*.51f,.025f,tin,Metal,5);
    V pipe=a+V(w*.4f,height+.12f,depth*.28f);
    rod(pipe,pipe+Y*.928f,.11f,steel,Metal,9);
    drum(pipe+Y*.912f,.168,.092,steel,Metal,.42f);
}
void roof_cluster(float s,float e) {
    float y=outside_level[s>0][e>0];
    frame({21.48f*s,y,13.915f*e},X*s);
    for(int i=0;i<6;i++){
        float x=-9.93f+i*3.937f;
        float h=r(1.25f,3.29f)+(((i+int(s)+2*int(e)+6)%4)==0?1.94f:0.f);
        int k=pick(9);
        V at={x,0,-2.22f+.62f*sinf(i*4.f+e+s)};
        // This side is opposite the existing rooftop houses.
        shack(at,r(2.75f,3.85f),r(2.89f,4.39f),h,choose({0x8eaaa6,0x805b44,0x8d8b7a,0x718c88,0x979086}),k);
        if(i%3==0)box(at+Y*(h+.282f),{3.07,.144,3.33},0x666668,RoofFelt);
        if(i==2||i==4) tank(at+V(.075f,h+.28f,.28f),.713f,false);
        V start=at+V(-1.42f,h+.28f,.7f);
        float reach=r(2.89,6.87);
        antenna(start,reach);
        for(int j=0;j<3;j++){
            float z=1.15f+j*.736f;
            rod({x-1.62f,h+.294f,z},{x+1.62f,h+.294f,z},.036f,iron,Metal,4);
            for(float u:{-1.62f,1.62f})
                rod({x+u,.012f,z},{x+u,h+.67f,z},.037f,iron,Metal,5);
        }
        if(i%2) {
            V q=at+V(0,h+.212f,0);
            for(float d:{-.4f,.46f})
                box(q+V(d,.297,.22),{.75,.61,.526},0x889389,Metal);
        }
        V peg=at+V(-1.f,0,6.54f);
        rod(peg,peg+Y*(h+1.14f),.041f,iron);
        cable(start+Y*(reach*.48f),peg+Y*(h+1.f),r(.68,1.41),.022f);
        if(i<5)cable(start+Y*(reach*.56f),start+V(4.21f,1.33f,.24f),.67,.024);
    }
    for(float u:{-4.71f,-4.35f,-.61f}){
        V a={-11.72,.22,u};
        rod(a,a+X*23.47f,.078f,iron,Metal,8);
        for(int i=0;i<11;i++){
            rod(a+X*i*2.27f,a+X*(i*2.27f+.133f),.111f,tin,Metal,6);
        }
    }
    for(float x:{-10.f,-4.62f,3.14f,9.75f}){
        light({x,1.69f,0},0xffce90,1.83f,4.18f);
        V a={x,0,4.731f};
        V b=a+Y*r(4.67,8.2);
        rod(a,b,.041f,iron);
        for(int i=0;i<5;i++)rod(b-Y*i*.192f-X*.666f,b-Y*i*.192f+X*.666f,.022f,steel,Metal,4);
    }
    frame();
}
void neighborhood(){
    frame();
    sidewalk();
    for(float s:{-1.f,1.f})for(float e:{-1.f,1.f})roof_cluster(s,e);
    rng.discard(492); // Keep the established roof and arcade prop sequence.
    frame();
}
