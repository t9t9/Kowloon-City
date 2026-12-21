// Additional geometry occupies only the verges and setback zones of each walkable block.
void roof_life(float side,float end) {
    frame({side*8.03f,top,end*16},Z*end);
    const float edge=side*end;
    // Aerial masts, low services, and lines of clothes along the parapet.
    for (float x : {-4.31f,4.28f}){
        for (float z : {-9.f,-1.f,8.95f}) {
            rod({x,0,z},{x,3.04,z},.033,rust);
            rod({x-.16f,2.82,z},{x+.16f,2.82,z},.035,iron);
        }
        for(float z:{-9.f,-1.f}){
            cable({x,2.86,z},{x,2.86,z+8},.49,.014,wire);
            cable({x+.13f,2.86,z},{x+.13f,2.86,z+8},.81,.019,wire);
        }
        for(int j=0;j<3;j++){
            V p={x,.109f+j*.126f,-9.81f};
            rod(p,p+Z*19.51f,.056f,iron,Metal,8);
            for(int k=0;k<=8;k++)rod(p+Z*k*2.3f,p+Z*(k*2.3f+.091f),.076f,rust);
        }
    }
    for(float z:{-8.48f,8.42f}){
        V p={4.37f*edge,0,z};
        rod(p,p+Y*3.41f,.046f,rust);
        bulb(p+Y*2.64f-X*edge*.25f,0xffc785,2.2f,5.1f);
        rod(p+Y*3.1f-X*edge*.29f,p+Y*3.1f,.032f,iron);
    }
    for(float z:{-5.94f,6.41f}){
        V a={2.1f*edge,0,z-1.54f};
        box(a+Y*.45f,{1.16f,.88,.835f},0x9f9f86,Metal,true);
        box(a+V(0,.48,.437),{1.05,.58,.046},wire,Metal);
        for(int i=0;i<11;i++) box(a+V(0,.22f+i*.053f,.466),{1.06,.018,.025},steel,Metal);
        rod(a+V(-.46,.6,0),a+V(-.46,1.35,0),.069f,iron);
    }
    laundry({-3.94f*edge,2.69f,3.52},{3.94f*edge,2.84f,3.52},.31f,7);
    for(float x:{-3.94f,3.94f}) rod({x,0,3.52},{x,2.94,3.52},.027f,iron);
    frame();
}
void tenement_details() {
    frame();
    for(float side:{-1.f,1.f}){
        for(float end:{-1.f,1.f})roof_life(side,end);
        // More irregular rooftop silhouettes on the non-walkable outer ring.
        for(float end:{-1.f,1.f}){
            float y=outside_level[side>0][end>0];
            frame({21.48f*side,y,13.915f*end});
            for(float x:{-5.39f,5.39f})box({x,.364,0},{.22,.73,24.1},0xa6a197,Cement);
            for(float z:{-11.98f,11.98f})parapet({0,0,z},10.79f,false);
            for(float z:{-9.4f,-3.77f,2.31f,8.83f}){
                float h=r(1.89,3.16),x=r(1.21,2.89)*side;
                box({x,h*.5f,z},{4.42,h,4.36},0x898578,Corrugated);
                box({x,h+.06f,z},{4.81,.147,4.81},choose({0x794838,0x567274,0x8c8983}),Sheet);
                panel({x,h*.51f,z+2.193f},3.32,h*.54f,Glass,pick(13),.83);
                panel({x,h*.51f,z-2.193f},3.32,h*.54f,Glass,12+pick(4),.06,white,-X);
                antenna({x+1,h,z},r(3.12,6.27));
                if(pick(2))tank({x-1,h+.12f,z},.81,false);
                cable({x,3+h,z},{-3.41f,4,z+3.f},.86,.023);
            }
        }
        // Entryway intercoms, stacks of rusty mail slots, and service cutoffs.
        for(float z:{-1.87f,.42f,5.14f}){
            frame({6*side,0,z},-side*X);
            int rows=z>4?2:4;
            for (float x:{-.28f,.28f})for (int j=0;j<rows;j++){
                float y=.734f+j*.338f;
                box({x,y,.187},{.546,.315,.248},choose({0x8f6145,0x556962,0x8f8c7d,0x6f4936}),Metal);
                box({x,y+.073f,.317},{.358,.043,.016},wire,Metal);
                box({x-.116f,y-.074f,.317},{.139,.045,.019},cream,Enamel);
                rod({x+.161f,y-.051f,.311},{x+.161f,y-.051f,.35},.022,steel,Gilt,7,1,true);
            }
            for(float h:{2.58f,2.73f}) rod({-1,h,.137f},{1,h,.137f},.039,rust);
            if(z<4)panel({-.15,2.24,.082},.42,.541,Paper,pick(4));
        }
        for(int k=0;k<9;k++){
            float y=k*3.5f;
            // Glazed partition, weathered door, pictures, curtain rails, and a small altar.
            frame({12.883f*side,y,.14},-side*X);
            panel({0,1.849,.019},2.45,1.63,Glass,12+pick(4),.254);
            for(int j=-3;j<=3;j++) box({j*.41f,1.839,.049},{.035,1.722,.061},iron,Metal);
            box({0,1.019,.083},{2.65,.11,.194},jade,Timber);
            rod({-1.53f,2.84,.163f},{1.53f,2.84,.163f},.031f,iron);
            for(float x:{-1.16f,1.16f})garment({x,2.81,.22},.56,1.94f,0x976253,false);
            panel({-2.49f*side,1.8f,.019},.77,1.11,Paper,k%4);
            frame({10.067f*side,y,.09f},side*X);
            for(float x:{-.732f,0.f,.732f}){
                box({x,1.79f,.054},{.67,.854,.083},0x57351b,Timber);
                panel({x,1.79f,.101},.59,.77,Paper,(k+int((x+1)*1.4))%4);
            }
            frame({9.825f*side,y,3.09},-side*X);
            for(float x:{-.86f,.86f})box({x,1.27,.034},{.124,2.541,.217},0x39695a,Timber);
            box({0,2.58,.03},{1.86,.139,.22},jade,Timber);
            panel({0,2.956,.072},.423,.405,Paper,2);
        }
    }
    frame();
    // An irregular fabric of electrical bundles with drops feeding each shop.
    for(float side:{-1.f,1.f}){
        for(int j=0;j<7;j++){
            V a={side*r(1.78,2.23),r(3.92,4.67),25.97};
            for(int i=0;i<4;i++){
                V b={side*r(1.68,2.51),r(3.91,4.7),a.z-5.f};
                cable(a,b,r(.39,.82),r(.011,.032),choose({wire,iron,0x482813}));
                if(j==0)cable(b,b+V(side*.769f,-1.52f,-.215f),.077f,.026f);
                a=b;
            }
        }
    }
    // Raised, tiled water header on the north lane.
    for(float z:{-23.f,-11.02f}){
        box({0,4.34f,z},{4.51,.29,1.46},0x655247,Metal);
        for(int i=0;i<6;i++) rod({-2.28f,4.64f,z-.45f+i*.177f},{2.28f,4.64f,z-.45f+i*.177f},.08f,iron);
        tube({0,4.11f,z},1.46,0xb3e6cb,2.4,5.22);
    }
    // Preserve antenna and shop layouts after moving the old background rows.
    rng.discard(628);
    frame();
    for(float d:{-1.f,1.f}){
        // Street lighting and rooftop services are also visible from the aerial view.
        for(float x:{-26.f,-14.f,0.f,12.f,24.f}){
            if(d<0 && x>=0)continue;
            V p={d*56.93f,0,x};
            rod(p,p+Y*7.36f,.092f,iron,Metal,8,.62);
            rod(p+Y*7.23f,p+V(d*1.34f,7.5f,0),.066,steel);
            tube(p+V(1.39f*d,7.36f,0),1.04f,0xffb46c,8.7f,10.1f,true);
        }
        for(float end:{-1.f,1.f}) {
            frame({8.3f*d,top,16*end});
            for(float z:{-7.13f,-3.69f,4.78f,8.43f}){
                V p={d*4.f,0,z};
                antenna(p,r(3.5,5.69));
                V anchor=p+V(-7.59f*d,0,1.051f);
                rod(anchor,anchor+Y*3.644f,.034f,0x776652,Metal,6);
                for(float k:{3.386f,3.513f})drum(anchor+Y*k,.068f,.062f,0xb6ad89,Enamel,1,8);
                cable(p+Y*3.17f,anchor+Y*3.45f,.78,.017);
            }
        }
        frame();
    }
    // Subtle cool spill on the uncovered court and the dark bend of the market.
    for(float z:{-14.f,0.f,12.f,21.f})light({0,4.65f,z},0x85bfdf,2.76,9.38);
    for(float s:{1.f,-1.f}) {
        light({4.29f*s,7.8f,-3.7f},0xffb977,1.62f,5.6f);
        light({7.1f*s,34.61,7.9f},0xb2d8ff,2.42f,8.7f);
    }
}
