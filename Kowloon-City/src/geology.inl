// Correlated terrain noise in metres. Sample frequencies stay below the
// grid's Nyquist limit at the skyline, including the coarse outer band.
static float stone_noise(float x,float z) {
    auto hash=[](int u,int v){
        uint32_t h=uint32_t(u)*0x8da6b343u+uint32_t(v)*0xd8163841u;
        h^=h>>16; h*=0x7feb352du; h^=h>>15; h*=0x846ca68bu; h^=h>>16;
        return float(h>>8)/8388608.f-1.f;
    };
    int i=int(floorf(x)),j=int(floorf(z));
    float u=ease(0,1,x-i),v=ease(0,1,z-j);
    return (1-v)*((1-u)*hash(i,j)+u*hash(i+1,j))+v*((1-u)*hash(i,j+1)+u*hash(i+1,j+1));
}
static float massif(float x,float z) {
    const float dist=sqrtf(x*x+z*z);
    if(dist<158.f)return 0;
    float warp=stone_noise(x*.014f,z*.014f)*15.f;
    float u=x+.32f*z+warp,v=z-.32f*x+.65f*warp;
    float crags=1-fabsf(stone_noise(u*.035f,v*.022f));
    float spine=1-fabsf(stone_noise(u*.012f,v*.012f));
    float rough=stone_noise(u*.067f,v*.059f)*2.6f+stone_noise(u*.138f,v*.114f)*1.18f;
    float gullies=stone_noise(u*.039f,v*.014f)*3.93f;
    // Long foothill spurs, a broken central pass and a second, taller range.
    float rise=ease(161,306,dist+warp+6.f*spine);
    float foothill=rise*(18+29*spine+6.7f*crags+gullies+rough);
    float peaks=67*mound(u,v,-164,-228,105,81)
              +51*mound(u,v,-26,-292,81,118)
              +38*mound(u,v,-274,11,81,108)
              +21*mound(u,v,202,-221,126,96);
    float far=ease(277,411,dist+warp);
    float horizon=far*(43+21*stone_noise(u*.0095f,v*.0083f)+12*spine);
    float gap=ease(232,307,z)*ease(255,109,x)*ease(-141,38,x);
    float spur=mound(x,z,-96,-214,78,84)*31.f + mound(x,z,48,-201,81,69)*24.f;
    float western=mound(x,z,-212,49,72,96)*19.f;
    return ease(158,182,dist)*(.82f*foothill+.69f*peaks*rise+horizon+spur+western)*(1-.52f*gap);
}

