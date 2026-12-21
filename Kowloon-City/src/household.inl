// Additional surfaces are fitted against the stair cores and perimeter of
// each room. The collision hulls and the usable landing widths stay unchanged.
void landing(int k,float s) {
    float y=k*3.5f;
    frame({7.961f*s,y,-3.145f});
    tier=1;
    for(int i=0;i<3;i++){
        V base={s*(1.55f-.13f*i),.17f,.119f};
        rod(base,base+Y*4.71f,i==0?.066f:.037f,i==1?steel:iron,Metal,8);
        for(float h:{1.68f,2.51f,4.14f})
            rod(base+Y*h,base+Y*(h+.08f),i==0?.079f:.045f,rust,Metal,8);
    }
    V sign={-.71f*s,3.13f,.081};
    box(sign,{1.21,.86,.094},0x453429,Metal);
    panel(sign+.053f*Z,1.167,.802,Label,k%3==0?9:10,.092);
    panel({.51f*s,2.99,.034},.69,.923,Paper,(k+2)%4,.01);
    for(float i:{0.f,.13f}){
        rod({-1.79f,4.104f+i,.096f},{1.79f,4.104f+i,.096f},.043f,steel);
        cable({-1.71f,4.122f+i,.17f},{1.47f,4.128f+i,.196f},.26f+i,.016f,wire);
    }
    frame({6.124f*s,y,-.61f},s*X);
    for(float x:{-1.16f,1.42f}) {
        box({x,2.32,.026},{.461,.64,.086},0x67594d,Metal);
        box({x,2.32,.083},{.412,.584,.046},0x817b63,Redpaint);
        for(float u:{-.082f,.082f}){
            V p={x+u,2.429,.103};
            rod(p,p+Z*.074f,.077f,iron,Metal,12,1,true);
            rod(p+Z*.074f,p+Z*.078f,.066f,0xc2b796,Enamel,12,1,true);
            box(p+V(0,.016,.084),{.069,.023,.007},wire,Metal);
            rod({x+u,1.165,.052},{x+u,2.09,.052},.022f,rust);
        }
        cable({x-.09f,2.06,.098},{x+.11f,2.16,.144},.34,.014);
        for(int j=0;j<4;j++)box({x,2.113f+.029f*j,.128},{.237,.014,.013},wire,Metal);
    }
    panel({.109,2.17,.016},.64,.89,Paper,(k+1)%4);
    tier=0;
    frame();
}
void kitchen(float s,int k) {
    float y=k*3.5f;
    V t={11.51f*s,y,.142f};
    tier=1;
    // Old blue and white crockery with turned profiles, tea and a bamboo tray.
    V a=t+V(-.241,.778,.139);
    turn(a,0x364b43,Enamel,{{.065,0},{.087,.034},{.098,.09},{.081,.125},{.063,.138}},18);
    drum(a+Y*.136f,.068,.02,0x40655b,Enamel,.86f);
    drum(a+Y*.154f,.017,.014,0x705130,Timber);
    rod(a+V(.07,.069,0),a+V(.164,.15,0),.031f,0x49655d,Enamel,9,.55f,true);
    for(int i=0;i<12;i++){
        float u=tau*i/12.f;
        rod(a+V(-.101f+.061f*cosf(u),.088f+.061f*sinf(u),0),
            a+V(-.101f+.061f*cosf(u+tau/12),.088f+.061f*sinf(u+tau/12),0),.011,0x526658,Enamel,6);
    }
    for(float x:{.075f,.293f}){
        V p=t+V(x,.779,-.089);
        turn(p,cream,Enamel,{{.029,.001},{.042,.044},{.048,.083},{.042,.086},{.038,.058}},12);
        drum(p+Y*.062f,.039,.002,0x71361c,Enamel);
    }
    V base={11.51f*s,y,-3.017f};
    frame(base);
    RGB trim=k%3==0?0x69503a:0x30584f;
    for(float x:{-1.04f,-.34f,.34f,1.04f}){
        box({x,.417,.589},{.661,.72,.044},trim,Timber);
        box({x,.423,.629},{.527,.552,.034},0x784b31,Timber);
        rod({x-.1f,.672,.65},{x+.1f,.672,.65},.018,steel,Gilt);
        box({x,2.527,.17},{.687,.834,.312},trim,Timber);
        float u=(x>0?.5f:0.f)+(std::abs(x)>.7?.258f:.013f);
        face({x,2.53,.332},X*.578f,Y*.706f,white,Shop,.038f,{u,.19f+(k%2)*.5f},{.201f,.246f});
        box({x,2.551,.349},{.634,.033,.042},trim,Timber);
        box({x-.246f,2.283,.379},{.025,.153,.044},steel,Gilt);
    }
    box({0,2.043,.201},{2.881,.089,.45},trim,Timber);
    for(int i=0;i<4;i++) {
        V p={.1f+i*.26f,1.206f,.216f};
        for(int j=0;j<=i;j++)turn(p+.042f*j*Y,cream,Faience,{{.05,.004},{.082,.062},{.086,.082},{.065,.08}},11);
    }
    box({.545,1.18,.193},{1.299,.047,.356},trim,Timber);
    tube({-.31,1.941,.38},.93f,k%2==0?0xc4fff8:0xffd68e,.57f,2.74f);
    // Two-tone tiled skirting, electricity trunking and a miniature shrine shelf.
    frame({10.054f*s,y,.14f},s*X);
    box({0,.503,.018},{4.1,1.005,.022},0x4e7868,Tile);
    box({0,1.034,.04},{4.11,.059,.047},0x4f4d39,Timber);
    for(float i:{2.76f,2.89f})rod({-1.96f,i,.097},{2.011f,i,.097},.022,iron);
    box({0,1.275,.12},{2.26,.059,.217},trim,Timber);
    for(int j=-2;j<=2;j++){
        V p={j*.398f,1.316,.137};
        if(j==0){
            drum(p,.067,.094,0xa34f1d,Gilt,1.23f,12);
            for(int i=-1;i<=1;i++){
                V b=p+V(i*.027f,.39f,.006f*i);
                rod(p+Y*.06f,b,.0039f,0xb65b25,Timber,4);
                rod(b,b+Y*.013f,.0045f,0xfa4a23,Glow,4,1,true,1.1f);
            }
        } else {
            drum(p,.04,.078,0xbe3226,Enamel);
            rod(p+Y*.079f,p+Y*.112f,.024,0xff4623,Glow,8,.67f,true,1.3f);
        }
    }
    // Ceiling beams hide the slab joint. Add a switch and a cloth by the door.
    frame();
    for(float z:{-2.13f,1.71f,3.99f})
        box({11.51f*s,y+3.202f,z},{2.868,.236,.174},0x817461,Timber);
    for(float x:{10.28f,12.65f})
        rod({x*s,y+3.048f,-2.87},{x*s,y+3.048f,5.727},.032,iron);
    box({10.114f*s,y+1.342f,2.095},{.09,.174,.107},cream,Enamel);
    box({10.162f*s,y+1.342f,2.095},{.036,.123,.056},0x59463c,Metal);
    tier=0;
}
void passage_utilities() {
    for(float side:{-1.f,1.f}) {
        for(int k=0;k<9;k++){landing(k,side); kitchen(side,k);}
        frame({14.46f*side,0,0},Z);
        tier=1;
        for(int i=0;i<=9;i++) {
            float z=i*5.24f-23.84f;
            float s=i%2?-1.f:1.f;
            V a={1.106f*s,0,z};
            rod(a,a+Y*2.787f,.071f,0x756656,Metal,8);
            for(float h:{.261f,1.994f,2.61f})
                rod(a+Y*h,a+Y*(h+.098f),.087,tin,Metal,8);
            cable(a+Y*2.708f,a+Y*2.681f+Z*4.93f,.281f,.026,wire);
            for(int j=0;j<2;j++)
                cable(a+Y*(2.8f+.061f*j),V(-s,2.77f+.074f*j,z+.34f),.229f,.013,wire);
            if(i%3==1) {
                box({0,2.53f,z},{.89,.424,.063},iron,Metal);
                for(float f:{1.f,-1.f})panel(V(0,2.53f,z+.036f*f),.849,.397,Label,i==4?11:10,.47,white,f*X);
            }
            if(i%3==0) {
                V q=a+V(-s*.026f,.117,.69);
                box(q,{.37,.22,.568},0x9b7852,Timber);
                box(q+V(.009,.244,.125),{.329,.266,.39},0x888c68,Timber);
            }
        }
        tier=0;
    }
    frame();
}
