// Swept Catmull-Rom curves: adjacent pieces share the same cross section.
// UV.y accumulates actual arc length, so painted lanes never stretch at bends.
void pathway(std::initializer_list<UV> pts,float width,bool loop,int style,float lift,bool survey=false){
    if(!survey)walks++;
    std::vector<UV> nodes(pts);
    int n=int(nodes.size());
    auto key=[&](int i){return nodes[loop?(i+n)%n:std::clamp(i,0,n-1)];};
    V prev[4];
    float length=0.f;
    for(int i=0;i<(loop?n:n-1);i++){
        UV a=key(i-1),b=key(i),c=key(i+1),d=key(i+2);
        UV A=-a+3*b-3*c+d,B=2*a-5*b+4*c-d,C=c-a;
        int steps=std::max(12,int(b.distance_to(c)*1.4f));
        for(int l=i?1:0;l<=steps;l++){
            float t=float(l)/steps;
            UV center=b+(C+(B+A*t)*t)*t*.5f;
            UV tangent=(C+2*t*B+3*t*t*A).normalized(),right={tangent.y,-tangent.x};
            if(style<3)path_margin.push_back({center,width*.5f+.2f});
            if(survey)continue;
            V section[4];
            for(int s=0;s<4;s++){
                float edge=s<2?-1.f:1.f;
                UV v=center+edge*right*(width*.5f+(s==0||s==3?.173f:0.f));
                section[s]=on_ground(v.x,v.y,lift);
            }
            if(i||l){
                float step=(section[1]+section[2]-prev[1]-prev[2]).length()*.5f;
                for(int s=0;s<3;s++){
                    auto& mesh=batch(section[s]);
                    V up=s==1||style>2?V():Y*.019f;
                    mesh.quad(prev[s]+up,prev[s+1]+up,section[s+1]+up,section[s]+up,
                        color(s==1?(style==3?0x706b61:(style==4?0x84755f:0x948a78)):(style>=3?0x837363:0xbeb69e)),{PathStone,float(s==1?style:2)},
                        {0,length},{1,length+step},Y,Y);
                }
                length+=step;
            }
            std::copy(section,section+4,prev);
        }
    }
}
void arc_line(V center,float radius,float a,float b,float thickness,RGB tint,int steps=44){
    for(int i=0;i<steps;i++){
        float t=a+(b-a)*i/steps,u=a+(b-a)*(i+1)/steps;
        V dir0={cosf(t),0,sinf(t)},dir1={cosf(u),0,sinf(u)};
        batch(center).quad(center+dir0*(radius-thickness),center+dir0*radius,
            center+dir1*radius,center+dir1*(radius-thickness),color(tint),{Limewash,0});
    }
}
void court_fence(V from,V to,int spans,float height) {
    V step=(to-from)/float(spans),up=Y*height;
    V dir=step.normalized();
    frame((from+to)*.5f,dir.cross(Y));
    hit({0,height*.5f,0},{(to-from).length(),height,.087});
    frame();
    for(int j=0;j<=spans;j++){
        V a=from+j*step;
        rod(a,a+up,.061,0x364f42,Band,6);
        drum(a,.156f,.45f,0x9b9584,Cement,.92f,7);
        if(j==spans)break;
        for(float k:{.024f,.51f,1.f})rod(a+up*k,a+up*k+step,.036,0x3e5946,Band,4);
        if(j%4==0)rod(a,a+step+up,.035,0x47573b,Band,5);
        tier=1;
        for(int k=1;k<19;k++){
            V q=a+step*(k/19.f);
            rod(q,q+up,.006,0x485848,Metal,3);
        }
        for(int k=1;k<23;k++){
            V q=a+up*(k/23.f);
            rod(q,q+step,.0056,0x485848,Metal,3);
        }
        tier=0;
    }
}
void ball_court(float x,float z,int type){
    V mid={x,.026f,z};
    RGB chalk=0xe9daba;
    face(mid,17.69f*X,-Z*31.54f,type?0x617665:0x747d6a,Yard);
    float w=14.7f;
    face(mid+Y*.016f,X*w,-.082f*Z,chalk,Limewash);
    arc_line(mid+Y*.017f,1.83f,0,tau,.083f,chalk);
    for(float s:{-1.f,1.f}){
        V base=mid+Z*(13.75f*s);
        V inner=base-Z*(5.48f*s);
        face(base+Y*.013f,X*w,-.085f*Z,chalk,Limewash);
        face(mid+V(w*.5f*s,.013,0),X*.086f,-Z*27.55f,chalk,Limewash);
        face(base+V(0,.01,-2.74f*s),X*4.66f,-Z*5.48f,0x855e49,Yard);
        for(float j:{-2.35f,2.35f})face(base+V(j,.014,-2.74f*s),X*.078f,-Z*5.48f,chalk,Limewash);
        face(inner+Y*.013f,X*4.76f,-.077f*Z,chalk,Limewash);
        arc_line(inner+Y*.017f,1.77f,0,tau,.076f,chalk);
        arc_line(base+Y*.017f-Z*s*1.56f,6.24f,s>0?tau*.5f:0.f,s>0?tau:tau*.5f,.081f,chalk);
        V post=base+Z*s*.929f,back=post+V(0,3.38f,-2.191f*s);
        rod(post,post+Y*2.748f,.113f,0x566450,Band,8);
        hit(post+Y*1.34f,{.24,2.68,.24});
        rod(post+Y*2.64f,back,.11f,0x485852,Band,8);
        box(back,{1.82,1.11,.083},0xe1dbcb,Enamel);
        for(float u:{-.32f,.32f}){
            face(back+V(u,-.19,-s*.051f),-X*s*.044,Y*.464,0x943d23,Redpaint);
            face(back+V(0,u*.67f-.19f,-s*.051f),-X*s*.68,Y*.041,0x943d23,Redpaint);
        }
        V rim=back+V(0,-.349,-s*.318f);
        for(int k=0;k<18;k++){
            V u={cosf(k*tau/18),0,sinf(k*tau/18)},v={cosf((k+1)*tau/18),0,sinf((k+1)*tau/18)};
            rod(rim+u*.227f,rim+v*.227f,.019f,0xbc4829,Redpaint,5);
            rod(rim+u*.227f,rim+v*.154f-Y*.35f,.006f,cream,Cotton,3);
        }
    }
}
void park_loop(bool survey){
    pathway({{6,73},{6,65},{15,60},{24,58},{33,61},{37,70},{34,77},{26,81},{17,82},{16,87},{24,89},{32,85},{32,90},{24,94},{10,94},{4,89},{3,85},{8,80},{16,76},{27,75},{30,70},{27,66},{20,65},{13,68},{11,74}},3.02f,true,0,.028f,survey);
}
void recreation(){
    pathway({{.1f,38},{-.52f,43},{-4,52},{-4,68},{-3,87},{-6,106}},4.2f,false,1,.047f);
    pathway({{-61,29},{-61.5f,37},{-58,47},{-54,49},{-47,49},{-32,44},{-17,44},{-2,42},{18,43},{38,41},{67,42},{88,40},{98,31}},3.7f,false,1,.031f);
    pathway({{0,48},{12,45},{24,48},{37,45},{44,50},{44,74},{40,87},{28,98},{11,100},{-2,97},{-21,94},{-36,81},{-44,65},{-48,50}},3.22f,false,1,.064f);
    park_loop(false);
    pathway({{47,74},{62,77},{85,76},{96,72}},3.23f,false,1,.043f);
    // Circular recessed square with two breaks in the curved seating wall.
    V plaza={9.37,.055,53.67};
    drum(plaza-Y*.061f,7.336f,.071f,0xb99772,Dust,1,84);
    for(float radius:{5.86f,6.315f,6.79f,7.17f}){
        arc_line(plaza+Y*.022f,radius,0,tau,.219f,0xccb393,84);
    }
    for(int j=0;j<36;j++){
        if(j==8||j==9||j==16||j==17||j==26||j==27||j==34||j==35)continue;
        float a=tau*j/36.f,b=tau*(j+1)/36.f;
        wall_between(plaza+V(cosf(a),0,sinf(a))*7.37f,plaza+V(cosf(b),0,sinf(b))*7.37f,.534f,.423f,0xae9671);
    }
    for(int i=0;i<2;i++)ball_court(55.8f+18.16f*i,59.17f,i);
    for(float z:{43.17f,75.15f})court_fence({46.6f,0,z},{83,0,z},10,4.14f);
    for(float x:{46.6f,83.f}){
        court_fence({x,0,43.17f},{x,0,57.53f},4,4.14f);
        court_fence({x,0,60.79f},{x,0,75.15f},4,4.14f);
        for(float z:{46.1f,71.86f}){
            V p={x,.025f,z};
            rod(p,p+Y*12.6f,.116f,0x656d67,Band,9,.69f);
            drum(p,.231f,.86f,0x8c8d79,Cement,1,8);
            box(p+Y*12.51f,{.42,.735,2.69},0x585b54,Band);
            face(p+V(x<50?.22f:-.22f,12.5,0),Z*(x<50?-2.35f:2.35f),Y*.646f,0xffedc5,Glow,1.88f);
            light(p+Y*11.31f,0xe0edff,15.f,22.f);
        }
    }
    for(int i=0;i<8;i++){
        float x=35.f+i*6.51f;
        tree(x,39.04f,r(4.89,7.31),true,true);
        tree(x,80.5f+r(-.5,1.47),r(4.6,7.71),true,true);
    }
    for(int i=0;i<11;i++)tree(88.32f+r(-1.22,1.97),48+i*4.82f,r(3.65,8.53),true,true);
    for(int i=0;i<6;i++){
        float z=49.37f+8.29f*i;
        streetlamp(-6.78f,z);
        garden_seat(-7.46f,z+2.61f,X);
    }
    for(int i=0;i<5;i++){
        streetlamp(41.87f,50.f+i*7.47f);
        garden_seat(41.491f,52.37f+i*7.62f+(i==1?2.65f:0.f),-X);
    }
    for(auto p:{UV(-14,52),UV(-15,60),UV(-10,72),UV(-13,84),UV(38,52),UV(37,56),UV(22,71),
                UV(1,65),UV(28,54),UV(17,50),UV(17,97),UV(9,98),UV(21,92),UV(39,94)}){
        tree(p.x,p.y,r(3.01,5.81),true,true);
        for(int i=0;i<23;i++)scrub(p.x+r(-1,1),p.y+r(-1,1),r(.08,.28));
    }
    for(int k=0;k<8;k++){
        garden_seat(48+k*5.3f,79.68f,-Z);
        streetlamp(45.f+k*6.13f,79.87f,4.8);
    }
    for(int i=0;i<27;i++)tree(r(46,92),r(89,102),r(4.71,8.41),false,true);
    wall_between({-110,0,104.86f},{97,0,104.86f},1.05f,.43f,0xa59985,false);
    wall_between({96.8f,0,104.86f},{96.8f,0,37.94f},1.43f,.39f,0xb6ae98,false);
}
