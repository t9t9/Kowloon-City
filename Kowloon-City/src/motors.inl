// The edge of the cleared site had just a few parked vehicles. The cabin
// slopes, rain gutters, door frames and steel wheels have independent profiles.
void saloon(float x,float z,float turn_angle,RGB paint,RGB roof,bool solid=true){
    V normal={sinf(turn_angle),0,cosf(turn_angle)};
    frame(on_ground(x,z,.021f),normal);
    if(solid)hit({0,.71,0},{4.33f,1.32,1.709f});
    constexpr RGB chrome=0xbab9ab, glass=0x2b393b, rubber=0x211e1c;
    box({0,.391,0},{4.184,.176,1.488},rubber,Vinyl);
    box({0,.643,0},{4.33,.446,1.669},paint,Redpaint);
    box({0,.879,0},{4.222,.113,1.632},paint,Redpaint);
    box({-.22,1.389,0},{1.806,.124,1.398},roof,Redpaint);
    box({-.22,1.453,0},{1.59,.04,1.313},roof,Redpaint);
    box({-.22,1.343,0},{1.88,.05,1.44},chrome,Gilt);
    for(float s:{-1.f,1.f}){
        V p={s*.832f-.225f,1.36f,0},q={s*1.423f-.156f,.9f,0};
        face((p+q)*.5f,-Z*s*1.348f,p-q,glass,Gilt);
        box({s*2.16f,.476f,0},{.153,.14,1.816},chrome,Gilt);
        box({s*2.162f,.682f,0},{.083f,.291,1.568},rubber,Metal);
        box({s*2.214f,.507f,0},{.03,.124,.51},s>0?0xece7db:0xb38736,Enamel);
        for(int j=0;j<5;j++)box({s*2.211f,j*.042f+.615f,0},{.034,.013,.817},chrome,Gilt);
        for(float f:{-1.f,1.f}){
            box({s*2.195f,.693f,f*.617f},{.09,.238,.375},chrome,Gilt);
            box({s*2.249f,.693f,f*.617f},{.041,.19,.328},s>0?0xe1d5b2:0xbf3424,Redpaint);
            rod(p+Z*.65f*f,q+Z*.753f*f,.061,paint,Redpaint,7);
            V hub={s*1.369f,.327f,f*.827f};
            rod(hub-Z*.18f*f,hub+Z*.092f*f,.321,rubber,Vinyl,18,1,true);
            rod(hub+Z*.093f*f,hub+Z*.106f*f,.208f,chrome,Gilt,18,.91,true);
            rod(hub+Z*.106f*f,hub+Z*.117f*f,.157f,0x4c4c48,Metal,16,1,true);
            rod(hub+Z*.117f*f,hub+Z*.151f*f,.117f,chrome,Gilt,12,.91f,true);
        }
        V upperA={-1.08,1.359,s*.695f},upperB={.656,1.359,s*.695f};
        V lowerA={-1.553,.904,s*.782f},lowerB={1.21,.904,s*.782f};
        auto& win=batch(at(upperA));
        if(s>0)win.quad(at(upperA),at(upperB),at(lowerB),at(lowerA),color(glass),{Gilt,0});
        else win.quad(at(upperB),at(upperA),at(lowerA),at(lowerB),color(glass),{Gilt,0});
        for(float t:{.04f,.48f,.91f})rod(upperA.lerp(upperB,t),lowerA.lerp(lowerB,t),.033f,chrome,Gilt,5);
        box({0,.61f,s*.846f},{4.32,.041,.041},chrome,Gilt);
        box({-.19,.934,s*.816f},{2.867,.044,.073},chrome,Gilt);
        for(float at_x:{-1.03f,-.047f,.946f})box({at_x,.67,s*.843f},{.018,.491,.018},0x332c25,Metal);
        for(float at_x:{-.86f,.124f})box({at_x,.812f,s*.859f},{.154f,.038,.047},chrome,Gilt);
        rod({.829,.923,.811f*s},{.869,1.07,.962f*s},.022,chrome,Gilt);
        box({.871,1.073,.981f*s},{.105,.117,.178},chrome,Gilt);
    }
    frame();
}
void mobility(){
    saloon(-59.72f,53.38f,-.59f,0x41586e,0x42586a);
    saloon(-95.5f,-6.93f,1.35,0x99845a,0xc5ba9c);
    saloon(25.6f,-36.53f,3.12f,0x88382d,0xcfc8ad);
    saloon(30.8f,-36.51f,3.154f,0x626e68,0x626e68);
    for(int k=0;k<8;k++){
        float x=104.82f+k*3.f;
        if(k%3!=1)saloon(x,41.67f,1.57f,choose({0x7a3b32,0xbca07e,0x4d695c,0x46474d,0xa8b0a9}),0x827870,false);
        face({x-1.49f,.061f,41.47f},X*.081f,-Z*5.61f,0xb2b7a8,Limewash);
    }
    pathway({{-38,32.9f},{-42,32.9f},{-51,32.8f},{-59,30},{-61.6f,22},{-60.52f,1},{-60.21f,-4},{-59.5f,-19},{-60,-28},{-54,-33}},4.82f,false,4,.031f);
    pathway({{-90,-33},{-104,-33},{-114,-41},{-115,-59}},6.28f,false,3,.069f);
    pathway({{-54,-33},{-68,-33},{-84,-33},{-90,-33}},6.28f,false,3,.037f);
    pathway({{35,-33},{48,-34},{58,-39},{60,-58},{67,-64},{94,-64},{139,-63}},6.72f,false,3,.042f);
    pathway({{61,24},{62,32},{72,36},{83,36},{89,43},{92,53},{99,56},{126,56}},6.16f,false,3,.051f);
    pathway({{133,-38},{134,-8},{132,9},{119,16},{107,17},{98,22},{99,42},{114,49},{139,49}},5.71f,false,3,.035f);
    face({115.9f,.015f,41.02f},X*26,-Z*8.62f,0x9a9486,Street);
    for(int i=0;i<11;i++){
        float x=97.24f+i*3.941f;
        tree(x,61.19f+r(-.91,.93),r(4.32f,8.48f),true);
        tree(x,-55.16f,r(4.3f,8.f));
    }
    for(int k=0;k<8;k++){
        float z=k*7.991f-37.95f;
        tree(93.54f,z,r(4.76,7.8),true,true);
        tree(104.f,z+1.144f,r(4.76,9.14f),true);
    }
    for(int k=0;k<7;k++){
        tree(44.62f+k*2.25f,-54.f,r(4.42,6.355));
        tree(-94.34f+k*8.643f,-57.86f,r(4.86,8.33));
    }
    for(int j=0;j<25;j++)scrub(-62.78f+r(-1.f,1.f),r(-9,8),r(.1,.3));
}
