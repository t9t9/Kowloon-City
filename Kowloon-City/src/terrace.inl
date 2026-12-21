// Deck furniture, corrugated infill rooms and foot-worn utility terraces.
// Locations are outside the walk from the stair enclosure to the bridge.
void lived_in_roof(float s,float end) {
    frame({8.03f*s,top,16*end},Z*end);
    float side=s*end;
    V hut={2.67f*side,0,.3f};
    V p=hut-X*1.571f*side+Y*1.178f+Z*.866f;
    // Glazed sliding door, ventilation bars and a shallow folded canopy.
    V base=at(p);
    frame(base,-X*s);
    box({0,0,.036},{1.427,2.334,.088},0x335a53,Band);
    panel({0,.279,.086},1.22,1.531,Sash,end>0?8:1,1.18f);
    reveal({0,.279,.179},1.243f,1.552f,.085f,0x284237,Band);
    for(int n=-3;n<=3;++n)box({n*.178f,.279,.188},{.021,1.53,.034},0x375945,Band);
    box({0,-.773,.098},{1.22,.504,.035},0x4d7565,Band);
    rod({.52,-.281,.129},{.52,.107,.129},.024f,tin,Gilt);
    for(float i:{-.683f,.683f})box({i,0,.108},{.085f,2.339f,.154f},0x385748,Band);
    box({0,1.192,.174},{1.71,.11,.473},0x79918b,Sheet);
    for(float z:{-.591f,.591f})rod({z,.879,.102},{z,1.15,.386},.023f,iron);
    box({0,-1.127f,.19},{1.6,.113,.46},0x8f8d78,Cement);
    frame({8.03f*s,top,16*end},Z*end);
    V cabin=V(2.444f*side,0,7.19f);
    if(s!=end) cabin.z+=.427f;
    ++headhouses;
    float height=(s>0?2.97f:3.41f)+(end>0?.19f:0.f);
    // Cantilevered eaves and mismatched zinc sheets make the extension
    // legible from both the narrow terrace and the overhead camera.
    box(cabin+Y*height*.5f,{3.55f,height,3.37f},0x93a298,Sheet,true);
    box(cabin+Y*(height+.008f),{3.999f,.155f,3.884f},0x59716d,Sheet);
    box(cabin+Y*(height+.139f)+Z*.83f,{3.57,.093,1.68},0x686154,RoofFelt);
    for(int i=-4;i<=4;i++) {
        V q=cabin+V(.42f*i,height+.108f,.0);
        rod(q-Z*1.92f,q+Z*1.92f,.018f,tin,Metal,5);
    }
    V door=cabin+V(0,0,-1.704);
    box(door+V(-.924f*side,1.17,-.028),{1.196,2.35,.084},0x325c4c,Band);
    panel(door+V(-.924f*side,1.484,-.081),.982,1.34,Sash,9,.514,white,-X);
    panel(door+V(.617f*side,1.44,-.033),1.58,1.112,Sash,12,.093,white,-X);
    for(int i=-4;i<=4;i++)box(door+V(.617f*side+i*.201f,1.44,-.066),{.036,1.21,.067},iron,Band);
    box(door+V(.617f*side,.837,-.101),{1.746,.068,.279},0x3b5149,Band);
    for(float x:{-1.619f,.984f})plant(door+V(x,0,-.297),1.163f);
    for(float z:{-.921f,.879f}){
        V q=cabin+V(-1.796f*side,1.52,z);
        panel(q,1.25,1.12,Sash,z<0?6:14,.83f,white,side*Z);
        for(float i:{-.628f,0.f,.628f})box(q+V(-.023f*side,0,i),{.064,1.178,.038},0x53695d,Band);
        box(q-Y*.621f,{.4,.094,1.351},iron,Band);
    }
    antenna(cabin+V(.84f*side,height+.159f,.74f),4.15f);
    // The worn work surface and the clothesline stay outside head height.
    V rack={-1.33f*side,2.391f,1.13f};
    for(float i:{-1.61f,1.61f}) {
        rod(rack+X*i-Y*2.39f,rack+X*i+Y*.191f,.031f,iron,Metal,7);
        hit(rack+X*i-Y*1.228f,{.082,2.33,.082});
    }
    drying_rack(rack,3.193f,0x657065);
    cable(rack-X*1.61f,rack+X*1.61f,.066f,.011f);
    for(int i=0;i<18;i++){
        V q={-3.45f*side+.69f*sinf(.387f*i),.009f,7.6f+.072f*i};
        face(q,X*.19f,-Z*.26f,choose({0x6e6862,0x725d42,0x91816a}),RoofFelt);
    }
    V a={-3.414f*side,.025f,-2.5f};
    for(int i=0;i<3;i++)plant(a+Z*i*.432f,.842f+i*.192f);
    frame();
    if(end>0) {
        cot({s*6.48f,top+.02f,13.49f},s);
        V q={s*7.47f,top,13.14f};
        stool(q,0x922c1c);
        drum(q+Y*.457f,.088f,.136f,0xd6d1b3,Faience,.971f);
        rod(q+Y*.593f,q+Y*.594f,.078f,0x614323,Enamel,12,1,true);
    }
}

// Two impromptu market carts, supply stacks and stained tiled drain runs
// along the sides leave a broad, unobstructed cross-passage.
void market_court(float s){
    frame();
    for(float t:{-1.f,1.f}){
        frame({s*court_center,.046f,t*8.41f},-Z*t);
        RGB shade=t*s>0?0x973d31:0x3f6d62;
        V a={-4.15f,0,1.418f};
        const float width=3.25f;
        V ridge=a+Y*2.841f-Z*.822f,slope=V(0,-.411f,1.88f);
        face(ridge+slope*.5f,X*width,-slope,shade,Canopy,1.f);
        face(ridge+slope*.5f-Y*.025f,-X*width,-slope,cream,Canopy,1.f);
        for(int i=-5;i<=5;i++)rod(ridge+X*i*.318f,ridge+X*i*.318f+slope,.011f,tin,Metal,5);
        for(float d:{-1.51f,1.51f}){
            V q=ridge+X*d;
            rod(q,q+slope,.033f,iron);
            rod(q,q-Y*2.824f,.034f,iron);
            rod(q+slope,q+slope-Y*2.43f,.034f,iron);
            hit(q+slope-Y*1.231f,{.084,2.411,.084});
        }
        rod(ridge+slope-X*1.62f,ridge+slope+X*1.62f,.041f,iron);
        for(int j=0;j<11;j++){
            V v=ridge+slope+X*((j-5)*.294f)-Y*.081f;
            box(v,{.295,.173,.038},j%2?shade:0xcab797,Band);
        }
        V counter=a+Z*.46f;
        box(counter+Y*.419f,{2.756,.836,.736},shade,Timber,true);
        box(counter+Y*.87f,{2.872,.076,.88},0x8e795b,Timber);
        panel(counter+V(0,.494,.374),1.1,.437,Label,t>0?13:2,.12f);
        if(s*t>0){
            for(int n=0;n<3;n++)provision(counter+V((n-1)*.878f,.915,0),n%2);
        } else {
            cooking(counter+V(-.71,.911,0));
            for(float p:{.116f,.5f,.817f})bowl(counter+V(p,.909,.098));
            stool(counter+V(-.38,0,.864),0x944331);
            stool(counter+V(.791,0,.883),0x45675d);
        }
        tube(counter+Y*2.378f,1.54f,t>0?0xffdb9a:0xecffde,2.62f,4.6f);
        lantern(counter+V(1.213f,2.042f,.327f),t<0,.624f);
        for(int j=0;j<4;j++)crate({3.78f+j*.543f,0,.641f},j%2?0x775438:0xa97b42);
        crate({3.991f,.345f,.697f},0x836847);
        projecting({2.713f,4.73f,.289f},s*t>0?4:7,t>0?0x62efb4:0xff412f,2.676f);
        for(float x:{-6.67f,-.12f,6.84f}){
            drain(x,.07f,28.8f,.075f);
            V riser={x,.0,.43};
            for(int k=0;k<7;k++) {
                V v=riser+Y*(2.98f*k+2.82f);
                rod(v,v+V(.11,.08,-.354),.062,iron,Metal,6);
                rod(v-Y*2.96f,v,.044f,0x425753,Metal,7);
            }
        }
        for(float x:{-.71f,1.67f,5.76f})plant({x,0,.72},r(1.117f,1.83f));
        frame({s*court_center,.045f,t*6.73f});
        for(int j=-7;j<=7;j++){
            V q={j*.801f,0,0};
            box(q,{.77,.018,.23},0x292927,Metal);
            for(int i=-5;i<=5;i++)box(q+X*(.066f*i)+Y*.012f,{.024,.014,.234},0x67635b,Metal);
        }
    }
    for(float normal:{1.f,-1.f}){
        float x=s*court_center-normal*7.16f;
        frame({x,0,0},X*normal);
        for(float u:{-7.f,-2.224f,2.164f,6.959f}){
            V riser={u,0,.491f};
            rod(riser,riser+Y*29.41f,.084f,0x988371,Band,8);
            for(int i=0;i<11;i++){
                V v=riser+Y*(.34f+i*2.807f);
                rod(v,v+Y*.117f,.103f,iron,Metal,7);
                rod(v,v+V(.12,.129,-.391),.055f,iron,Metal,6);
            }
        }
        for(int j=0;j<3;++j){
            float level=4.029f+j*.16f;
            V a={-7.21f,level,1.13f};
            cable(a,a+X*7.27f,.241f+j*.124f,.026f);
            cable(a+X*7.27f,a+V(14.42,.212,0),.76f-j*.171f,.026f);
        }
    }
    frame();
}
