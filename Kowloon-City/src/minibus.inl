// Open cabin and curved pressed roof. All dimensions in metres.
void minibus(V p, float angle) {
    frame(p,{sinf(angle),0,cosf(angle)});
    const RGB paint=0xdacdAB, red=0x963126, black=0x221e1b;
    hit({0,1.38,0},{6.68,2.54,2.18});
    box({0,.546,0},{6.34,.38,1.91},black,Vinyl);
    box({0,.625,0},{6.42,.33,2.12},red,Redpaint);
    box({0,1.056,0},{6.50,.60,2.12},paint,Redpaint);
    box({0,1.355,0},{6.52,.046,2.145},0x8b8a7d,Gilt);
    // Curved side shoulders meet a very gently cambered roof.
    box({0,2.675,0},{6.49,.077,1.42},red,Redpaint);
    for(float s:{1.f,-1.f}){
        auto arc=[s](float a){return V(0,2.338f+.335f*sinf(a),s*(.706f+.359f*cosf(a)));};
        for(int j=0;j<9;j++){
            V a=arc(j*tau/36.f), b=arc((j+1)*tau/36.f);
            face((a+b)*.5f,s*X*6.51f,b-a,red,Redpaint);
            face((a+b)*.5f-Y*.04f,-s*X*6.45f,b-a,0x92866e,Vinyl);
        }
        if(s>0) for(float x:{-2.88f,-2.04f,-1.23f,-.42f,.35f,1.18f,2.03f,2.89f}){
            rod({x,2.716,-.77},{x,2.716,.77},.013f,red,Redpaint);
        }
        // Rubber-lined sliding windows with break-up in the livery under them.
        for(float y:{.715f,.788f,1.252f,1.331f,2.31f}){
            box({0,y,s*1.069f},{6.48,.027,.035},y<1.f?0xad9b79:0x655948,Gilt);
        }
        box({0,2.345,s*1.033f},{6.5,.115,.074},paint,Redpaint);
        for(int j=0;j<=7;j++){
            float x=-3.19f+j*.91f;
            box({x,1.86,s*1.019f},{.101,1,.112},paint,Redpaint);
            if(j==7)continue;
            V w={x+.454f,1.842f,s*1.047f};
            for(float u:{-.385f,.385f})box(w+u*X,{.038,.941,.054},black,Vinyl);
            for(float v:{-.447f,.19f,.441f})box(w+v*Y,{.808,.044,.066},black,Vinyl);
            box(w+Y*.18f+Z*(s*.028f),{.804,.019,.029},steel,Gilt);
            box(w+V(0,.301f,-s*.029f),{.769,.199,.029},0x283840,Enamel);
            if(j==5){
                box({x+.04f,.942,s*1.066f},{.021,.798,.026},black,Vinyl);
                box({x+.756f,1.18,s*1.076f},{.15,.038,.056},iron,Gilt);
            }
        }
        panel({0,1.027f,s*1.078f},1.92,.426,Label,3,.09f,white,s*X);
        for(float a:{-1.f,1.f}){
            V q={a*2.1f,.442f,s*1.124f};
            rod(q-Z*s*.31f,q,.441,0x252526,Vinyl,28,1,true);
            rod(q,q+Z*s*.031f,.297,0x887e6a,Gilt,24,1,true);
            rod(q+Z*s*.03f,q+Z*s*.04f,.235,0x3c3836,Metal,24,1,true);
            rod(q+Z*s*.036f,q+Z*s*.08f,.133,steel,Gilt,20,.79f,true);
            for(int i=0;i<8;i++){
                V b=q+V(cosf(tau*i/8.f)*.173f,sinf(tau*i/8.f)*.173f,s*.038f);
                rod(b,b+Z*s*.021f,.026f,tin,Gilt,6,1,true);
            }
            for(int i=0;i<14;i++){
                float theta=i*tau/28.f;
                V b=q+V(cosf(theta),sinf(theta),0)*.482f-Z*s*.048f;
                rod(b,q+V(cosf(theta+tau/28.f),sinf(theta+tau/28.f),0)*.482f-Z*s*.048f,.034,paint,Redpaint,5);
            }
        }
        // Side mirrors with a chrome bracket, clearance lamps and rubbing strips.
        rod({2.93,2.246,s*1.05f},{3.13,2.21,s*1.357f},.02,black);
        rod({3.13,2.21,s*1.357f},{3.13,1.947,s*1.357f},.018,black);
        box({3.13,1.997,s*1.357f},{.091,.237,.144},iron,Enamel);
        for(int j=0;j<4;j++) {
            float x=-2.46f+j*1.116f;
            box({x,1.414,s*.658f},{.171,.652,.683},0x5e492d,Vinyl);
            box({x+.18f,1.097,s*.658f},{.52,.132,.66},0x62533e,Vinyl);
            rod({x,1.683,s*.367f},{x,1.683,s*.95f},.071,0x5e492d,Vinyl,12);
        }
        // Front and rear panels. Brushed trim, badges, tail lamps and a luggage hatch.
        box({s*3.246f,1.236,0},{.084,.46,2.085},paint,Redpaint);
        box({s*3.253f,1.905,0},{.072,.948,.071},paint,Redpaint);
        box({s*3.244f,2.42,0},{.084,.298,1.913},red,Redpaint);
        box({s*3.242f,2.61,0},{.08,.139,1.548},red,Redpaint);
        box({s*3.28f,.504,0},{.165,.153,2.16},0x706f69,Gilt);
        box({s*3.34f,.509,0},{.059,.077,2.196},black,Vinyl);
        for(float y:{.659f,.752f,1.361f,1.431f,2.285f}){
            box({s*3.293f,y,0},{.036,.026,2.083},y>1.4?black:steel,y>1.4?Vinyl:Gilt);
        }
        box({s*3.278f,.899,0},{.055,.228,.89},black,Metal);
        for(float y:{.808f,.856f,.905f,.954f,.993f})
            box({s*3.314f,y,0},{.024,.013,.832},steel,Gilt);
        panel({s*3.301f,2.434,0},1.02,.265,Label,14,1.2,white,-s*Z);
        panel({s*3.328f,.663,0},.59,.15,Label,11,.17,white,-s*Z);
        for(float e:{-1.f,1.f}){
            V q={s*3.28f,.899f,e*.787f};
            rod(q-X*s*.046f,q+X*s*.064f,.14f,black,Vinyl,18,1,true);
            rod(q+X*s*.052f,q+X*s*.079f,.122f,steel,Gilt,18,1,true);
            rod(q+X*s*.079f,q+X*s*.088f,.092f,s>0?0xffe0a6:0xff2915,Glow,18,1,true,s>0?4.5f:2.5f);
            box(q+Y*.197f,{.083,.061,.169},0xff7723,Glow,false,.84f);
            box({3.246f*s,1.86f,e*.985f},{.122,.961,.11},paint,Redpaint);
            V w={s*3.292f,1.473f,e*.55f};
            rod(w,w+V(0,.179f,.161f),.012f,black);
            rod(w+V(0,.098f,-.128f),w+V(0,.24f,.337f),.017,black);
            light(q+X*s*.31f,s>0?0xffdfa5:0xff431e,s>0?1.f:.33f,2.74f);
        }
    }
    tube({.42,2.49,0},2.41f,0xffcf88,.93f,3.54f);
    box({2.82,1.467,0},{.52,.177,1.88},0x362c29,Vinyl);
    box({2.2,1.38,.613},{.20,.76,.68},0x3c3126,Vinyl);
    frame();
}
