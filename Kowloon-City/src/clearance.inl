// Keep the long sightline to the southwest corner open. Most rubble and
// laundry are pushed to either side of the worn diagonal across the lot.
void wire_run(UV start,UV end,int sections,float h){
    V a,b;
    for(int i=0;i<=sections;i++){
        UV p=start.lerp(end,float(i)/sections);
        b=on_ground(p.x,p.y,-.041f);
        V top=b+V(.043f*sinf(3.72f*i),h+r(-.08,.12),.073f*cosf(i*.46f));
        rod(b,top,.039,0x52504a,Metal,7);
        if(i%4==0)rod(b+.82f*(top-b),b+V(.48f,.014,.49f),.024f,iron);
        if(i){
            for(float t:{.31f,.79f,1.12f,1.38f})
                cable(a+Y*t,b+Y*t,t==1.12f?.192f:.079f,.0095f,0x565249,5);
            V v=b-a;
            frame((a+b)*.5f,V(v.x,0,v.z).normalized().cross(Y));
            hit({0,.72,0},{v.length(),1.53,.095});
            frame();
        }
        a=b;
    }
}
void shanty(float x,float z,V n,float w,float d,RGB tint){
    frame(on_ground(x,z,-.17f),n);
    box({0,1.35,0},{w,2.71,d},tint,Sheet,true);
    box({0,2.73,0},{w+.47f,.193,d+.71f},0xc8bba3,Band);
    for(int j=-3;j<=3;j++)box({w*j*.142f,2.843,0},{.052,.057,d+.64f},0xa3957b,Band);
    box({w*.247f,1.19f,d*.5f+.042f},{1.04,2.38,.132},0x637973,Band);
    panel({-w*.184f,1.63f,d*.5f+.061f},w*.37f,1.19,Sash,5,1.22);
    for(int j=-2;j<=2;j++)box({w*(-.184f+.079f*j),1.64f,d*.5f+.079f},{.026,1.311,.053},iron,Metal);
    for(float u:{-.45f,.45f})box({w*u,1.34f,d*.5f+.092f},{.091,2.711,.081},0x55453b,Band);
    frame();
}
void clearance(){
    for(const auto& bank:banks){
        for(int i=0;i<93;i++){
            float a=r(0,tau),k=r(.19,1.23);
            V at=on_ground(bank.x+cosf(a)*bank.w*k,bank.z+sinf(a)*bank.d*k);
            float size=pick(8)?r(.048,.209f):r(.245f,.525f);
            if(i%4==0)scrub(at.x,at.z,r(.21,.64));
            else if(i%7==0){
                frame(at,V(sinf(a),0,cosf(a)));
                box({0,size*.23f,0},{size*1.93f,size*.565f,size*.86f},choose({0x9a513b,0xbf865e,0xa3a28e}),Cement);
                frame();
            } else {
                tier=size<.181f?2:0;
                lump(at,{size,size*.552f,.81f*size},choose({0xc1a086,0xa88971,0xc6b697,0xb19b7a,0x986d57}),Granite,5,3,.21);
                tier=0;
            }
        }
    }
    for(int i=0;i<1500;i++){
        V q=on_ground(r(-106,-34),r(38,91),.008f);
        if(i%4==0){
            if(std::abs(q.z-.70f*q.x-86)>9)scrub(q.x,q.z,r(.124,.326),7);
            continue;
        }
        tier=1;
        float a=r(0,tau),k=r(.034f,.141f);
        V u=V(cosf(a),0,sinf(a));
        if(i%8==0)face(q+Y*.014f,u*.181f,Y.cross(u)*.14f,choose({0xac9a76,0xccc7a4,0x77594c}),Cotton);
        else lump(q,V(1,.54,.71)*k,choose({0xb68665,0x77664a,0xebd2aa,0xc6ad8e}),Granite,4,2);
        tier=0;
    }
    wire_run({-104,35},{-85,34.72f},7,1.55f);
    wire_run({-84,34.77f},{-75,34.15f},3,1.55f);
    wire_run({-66,39.31f},{-48,43},7,1.52f);
    wire_run({-48,43},{-41,42.81f},3,1.52f);
    for(int j=0;j<2;j++){
        V a=on_ground(-81.47f,18.48f+2.71f*j),b=on_ground(-69.2f,19.42f+2.84f*j);
        for(auto q:{a,b}){
            rod(q,q+Y*2.31f,.049,0x76553a,Timber,6);
            hit(q+Y*.95f,{.108,1.94,.11});
        }
        laundry(a+Y*2.25f,b+Y*2.25f,.36f,j?12:17);
    }
    for(float z:{-22.f,-7.f,16.f,23.f,33.8f,67.f,88.f})tree(-100+r(-6,4),z,r(5.5f,9.4f),true,true);
    for(int i=0;i<18;i++)tree(-106.f,r(-42.f,89.f),r(3.54f,6.03f),false,true);
    for(int i=0;i<7;i++)tree(-89.6f+5*i,-26.4f+r(-3,3),r(4.85,8.28),true,true);
    shanty(-75.61f,-9.41f,Z,5.18f,4.18f,0x97a396);
    shanty(-75.01f,-17.47f,X,4.94f,4.76f,0x989586);
    shanty(-89.42f,14.1f,X,3.758f,4.96f,0xaaa18d);
    shanty(-20.84f,55.1f,-Z,5.98f,4.34f,0xc7b294);
    shanty(-48.71f,82.43f,Z,4.63f,4.63f,0x9d947b);
    shanty(-35.93f,93.41f,X,4.51f,4.87f,0xa69a87);
    wall_between({-109.82f,0,-62.f},{-109.82f,0,105.f},1.1f,.48f,0xaa9b7a,false);
    wall_between({96.81f,0,37.94f},{96.81f,0,-62},1.04f,.42f,0xa69c89,false);
}
