// Local space faces into the lane. Keep knees clear of the line of travel.
void lantern(V p, bool pale, float cord) {
    rod(p+Y*.42f,p+Y*cord,.009,wire,Metal,5);
    turn(p,pale?0xfbbf80:0xcd160b,Silk,
        {{.058,-.278},{.133,-.26},{.185,-.20},{.222,-.10},{.231,0},
         {.223,.105},{.181,.204},{.135,.261},{.064,.277}},24,pale?.56f:.78f);
    for(float s:{-1.f,1.f}){
        drum(p+Y*(s*.278f-.027f),.116,.054,0x513027,Metal,1,20);
        drum(p+Y*(s*.259f-.01f),.133,.011,0xe2b752,Gilt,1,20);
    }
    rod(p+Y*.302f,p+Y*.425f,.018,0xb79053,Gilt);
    for(int i=0;i<12;i++){
        float t=tau*i/12.f;
        V d=V(cosf(t),0,sinf(t));
        V a=p+d*.121f-Y*.278f;
        for(UV uv:{UV(.138,-.261),UV(.188,-.20),UV(.226,-.10),UV(.234,0),
                   UV(.226,.105),UV(.184,.204),UV(.138,.261),UV(.117,.278)}){
            V b=p+d*uv.x+Y*uv.y;
            rod(a,b,.0028,pale?0x8e6235:0x862418,Metal,4);
            a=b;
        }
    }
    for(int j=-3;j<=3;j++)
        rod(p+V(0,-.29,.01f*j),p+V(.013f*j,-.463f-.019f*(j%3),.012f*j),.008,0xaa2314,Rag,4);
    light(p+Y*.022f,pale?0xffc17c:0xff532a,pale?.51f:.47f,2.65);
}

void provision(V p, int fruit) {
    // A slatted produce box with a shallow tilted display.
    box(p+Y*.055f,{.73,.11,.51},0x715139,Timber);
    for(float s:{-.5f,.5f}) {
        for(float y:{.08f,.167f}){
            box(p+V(.72f*s,y,0),{.026,.065,.548},0xb88952,Timber);
            box(p+V(0,y,.519f*s),{.746,.064,.023},0xc79357,Timber);
        }
        for(float z:{-.22f,.22f})box(p+V(.64f*s,.115f,z),{.05,.23,.04},0x947048,Timber);
    }
    for(int j=0;j<3;j++)for(int i=0;i<5;i++){
        V q=p+V((i-2)*.127f+.013f*sinf(j*2+i),.172f+.012f*cosf(j*4+i),.14f*(j-1));
        bool ripe=(i+j*11)%4;
        RGB dye=fruit?(ripe?0xda4f28:0x8c3614):(ripe?0xe69521:0x9fac43);
        turn(q,dye,Enamel,{{.007,-.061},{.05,-.038},{.065,.004},{.055,.05},{.023,.064},{.001,.057}},9);
        if((i+j)%2==0){
            rod(q+Y*.051f,q+Y*.083f,.005,0x624026,Timber,4);
            rod(q+Y*.062f,q+V(.054,.089,.01),.017,0x456028,Rag,4,.08);
        }
    }
    panel(p+V(.104,.14,.285),.216,.126,Label,13,.06);
}

void shop_life(int type,int name,int index,RGB trim,V rim) {
    tier=1;
    // Enamel price cards at different depths, foldable gate and overhead tracks.
    float offset=(index%4)*.046f;
    box({.0,2.573,.238},{4.11,.068,.15},iron,Metal);
    for(float side:{-1.f,1.f}){
        for(int i=0;i<5;i++) {
            V p={side*(1.829f-i*.064f),.12f,.122f};
            for(int k=0;k<4;k++) {
                V a=p+Y*(k*.59f);
                rod(a,a+V(side*.115f,.48,0),.0085,tin,Metal,4);
                rod(a+Y*.48f,a+X*(side*.115f),.0095,iron,Metal,4);
            }
        }
        for(float y:{.38f,.97f,2.49f}){
            box({side*1.953f,y,.235},{.111,.173,.043},0x876856,Metal);
            rod({side*1.953f,y,.256},{side*1.953f,y,.281},.024f,steel,Metal,6,1,true);
        }
        V a=V(side*2.14f,3.024,.306);
        rod(a,a+V(side*.31,.32,.19),.03f,wire);
        cable(a+V(-side*.32,.19,.06),a+V(0,.055,.03),.22,.014);
    }
    V plate={1.505f,2.159f-offset,.448f};
    if(index%3!=1) {
        box(plate,{.641,.42,.035},iron,Metal);
        panel(plate+Z*.023f,.625,.409,Label,type==0?1:(type==3?8:2),.26);
        for(float x:{-.245f,.245f})rod(plate+V(x,.20,0),V(1.505f+x,2.64,.25),.005,wire);
    }
    if(index%4==2 || index==5){
        V p=V(-1.92,2.19,.632);
        rod(p+Y*.5f,p+V(0,.68,-.41),.021f,iron);
        lantern(p,true,.61);
    }
    if(index%4!=3){
        // Hanging drums of electrical cable and ceramic isolators.
        for(int j=0;j<3;j++){
            V a={-2.21f+j*.037f,2.45f,.50f};
            V b={-1.26f,2.51f,.35f+j*.071f};
            cable(a,b,.16f+j*.071f,.012f,0x352c22);
            rod(b,b+Y*.124f,.031f,0xd8ccb0,Enamel,7);
        }
    }
    // Individual folds, rolled seams and binding tape on the awnings.
    RGB fabric=index%4==0?0x82362d:(index%4==1?0x26645d:(index%4==2?0x495762:0x9e683d));
    const int segments=32;
    for(int j=0;j<segments;j++){
        float a=j/float(segments),b=(j+1)/float(segments);
        auto edge=[&](float u,int lower){
            float crease=.03f*cosf(64.f*u+name);
            return at(rim+V((u-.5f)*4.795f,lower?-.19f-.087f*sinf(3.14159f*u)-crease:-.018f,
                            .041f+(lower?.07f:0.f)+crease));
        };
        V p=edge(a,0),q=edge(b,0),s=edge(b,1),t=edge(a,1);
        auto& dest=batch(p);
        dest.quad(p,q,s,t,color(fabric),{Canopy,float(index%3)},{4.795f*a,0},{4.795f*b,.24});
        dest.quad(q,p,t,s,color(fabric),{Canopy,float(index%3)},{4.795f*b,0},{4.795f*a,.24});
    }
    if(index%3==1){
        for(float u:{-.93f,.21f}){
            V a=rim+X*u-Y*.27f;
            rod(a,a+Y*.23f,.012,iron);
            rod(a,a+V(.638,0,0),.016,wire);
        }
    }
    tier=2;
    if(type==0){
        // The service side of the counter has an enamel skirting and drain.
        for(float y:{.138f,.861f,.948f})
            box({-.615,y,.233},{2.46,.035,.036},y>.90f?tin:0x184538,Metal);
        for(float x:{-1.54f,-1.253f,-.973f}){
            V a={x,1.034f,.132f};
            for(int j=0;j<4;j++) {
                turn(a+Y*.043f*j,0xe4e0ce,Faience,
                    {{.045,.005},{.061,.02},{.10,.063},{.104,.083},{.096,.086},{.041,.02}},15);
            }
        }
        for(int i=0;i<3;i++)jar({.001f+i*.171f,1.032,-.456},.84f+.14f*i,i==0?0x5d3322:0x992413);
        for(int j=0;j<3;j++){
            V p={-1.33f+j*.419f,2.19,-.283};
            float d=.12f+.035f*j;
            rod(p+Y*.22f,p+Y*.42f,.018,iron);
            rod(p+Y*.145f,p+Y*.245f,.025,0x8c4d32,Timber,6);
            rod(p-Z*.04f,p+Z*.05f,d,0x907860,Gilt,18,1,true);
            rod(p+Z*.05f,p+Z*.055f,d*.87f,0x493932,Metal,18,1,true);
        }
    } else if(type==1 || type==2){
        V base={-1.601f,.672f,.581f};
        provision(base,index%2);
        if(type==2)provision({-.831,.04,.635},1-index%2);
        if(index%2==0){
            panel({-.60,.541,.224},1.68,.602,Label,type==2?13:2,.18);
            box({-.60,.859,.251},{1.78,.032,.081},steel,Metal);
        }
    } else {
        for(float x:{-.91f,1.04f}){
            box({x,1.94,-3.58},{1.74,1.71,.125},trim,Timber);
            panel({x,1.92,-3.51},1.61,1.56,Stockroom,6,.46);
            tube({x,2.834,-3.30},1.56,0xb6fff3,.51f,2.2f);
        }
    }
    tier=0;
}
