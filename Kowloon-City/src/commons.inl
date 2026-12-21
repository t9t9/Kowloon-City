// Closed, irregular stone volumes for the construction yard and paths.
void lump(V p,V radii,RGB tint,Mat mat,int count=7,int levels=4,float skew=.18f) {
    float phase=r(0,tau);
    auto point=[&](int i,int j){
        float ang=tau*(i%count)/count+phase+.17f*j;
        float lat=tau*(.5f*j/levels-.25f);
        float cr=cosf(lat);
        float radius=std::max(cr,.006f)*(1+skew*sinf(3*ang+.41f*j)+skew*.43f*cosf(7*ang+.731f*j));
        return p+V(cosf(ang)*radius*radii.x,(sinf(lat)+skew*.63f*cr*sinf(ang*5.1f))*radii.y,
                   sinf(ang)*radius*radii.z);
    };
    auto& out=batch(p);
    for(int j=1;j<=levels;j++)for(int i=0;i<count;i++){
        V a=point(i+1,j),b=point(i,j),c=point(i,j-1),d=point(i+1,j-1);
        float w=(a-b).length(),h=(a-d).length();
        out.quad(a,b,c,d,color(tint),{float(mat),phase},{p.x,p.z},{p.x+w,p.z+h});
    }
}
#include "grove.inl"
void scrub(float x,float z,float h,int count=9){
    V pos=on_ground(x,z,-.02f);
    float twist=r(0,6.28f);
    for(int j=0;j<count;j++){
        float a=twist+2.41f*j;
        V u=V(cosf(a),0,sinf(a)),v=Y.cross(u);
        V at=pos+u*h*r(.04,.69);
        at.y=grade(at.x,at.z)-.014f;
        V top=at+(Y*r(.54f,1.27f)+u*r(.39,.83))*h;
        V delta=v*h*r(.019f,.062f);
        RGB c=choose({0x849343,0xc7a65f,0x9d9149,0x818f48,0xb4b963});
        auto &q=batch(at);
        auto pair=[&](V a,V b,V u,V v){
            q.quad(a-u,a+u,b+v,b-v,color(c),{CanopyLeaf,0});
            q.quad(a+u,a-u,b-v,b+v,color(c),{CanopyLeaf,0});
        };
        V mid=at.lerp(top,.57f)+Y*h*.196f;
        pair(top,mid,delta*.058f,delta*.67f);
        pair(mid,at,delta*.67f,delta);
    }
}
void streetlamp(float x,float z,float h=4.f,bool lit=true){
    V foot=on_ground(x,z);
    rod(foot,foot+Y*h,.069,0x475455,Band,9,.713);
    drum(foot,.176f,.49f,0x434740,Band,.721f,8);
    turn(foot+Y*h,0x475148,Band,{{.058,-.026},{.232,.03},{.238,.079}},10);
    drum(foot+Y*(h+.079f),.19,.352,0xffd69e,Enamel,1.32f,10);
    rod(foot+Y*(h+.08f),foot+Y*(h+.424f),.194,0xffd9a7,Glow,10,1.329f,false,1.49f);
    turn(foot+Y*h,0x475148,Band,{{.291,.422},{.296,.481},{.097,.559},{.003,.59}},10);
    if(lit)light(foot+Y*(h-.263f),0xffc98b,5.7f,h+3.31f);
    hit(foot+Y*1.6f,{.15,3.21,.15});
}
void garden_seat(float x,float z,V out) {
    frame(on_ground(x,z),out);
    for(float s:{-.75f,.75f}){
        for(float a:{-.19f,.19f})box({s,.212f,a},{.07,.424,.081},iron,Metal);
        box({s,.39,0},{.09,.075,.571},iron,Metal);
        rod({s,.366,-.22},{s,.93,-.341},.042,iron);
    }
    for(int i=-2;i<=2;i++)box({0,.454f,i*.102f},{1.92,.061,.091},0x98623a,Timber);
    for(int i=0;i<3;i++)box({0,.641f+i*.127f,-.246f-i*.026f},{1.97,.104,.048},0x825236,Timber);
    hit({0,.31,-.03},{1.91,.625,.565});
    frame();
}
void wall_between(V a,V b,float height,float thickness,RGB c,bool solid=true){
    V delta=b-a;
    V dir=V(delta.x,0,delta.z).normalized();
    frame((a+b)*.5f,dir.cross(Y));
    box({0,height*.5f,0},{delta.length()+.024f,height,thickness},c,Cement,solid);
    box({0,height+.022f,0},{delta.length()+.04f,.07,thickness+.06f},0xbcae95,Limewash);
    frame();
}
