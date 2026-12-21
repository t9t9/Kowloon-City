void arcade(){
    // Separate seeded dressing pass. The market's original sequence and
    // collision shapes are independent of any additions here.
    frame();
    rng.seed(82613);
    for(float sign:{1.f,-1.f}){
        tier=1;
        // Surface mounted services on both sides of the central light well.
        for(float y:{4.47f,8.31f,11.76f,15.16f,19.42f,25.23f}){
            V a={sign*5.91f,y,-5.71f};
            for(int i=0;i<3;i++){
                V d=a+V(-sign*.127f*i,i*.067f,0);
                rod(d,d+Z*6.09f,.044f,rust,Metal,7);
                cable(d+Z*5.41f,d+Z*11.48f,.22f+i*.19f,.012f,wire,10);
            }
            rod(a+Z*5.81f,a+V(-sign*.477f,.35f,5.81),.049,iron);
            if(y<14) {
                V shelf=a+V(-sign*.429f,.13f,3.71f);
                box(shelf,{.72,.059,1.74},0x637870,Metal);
                for(int i=-1;i<=1;i++)plant(shelf+Z*i*.49f,.72f+.22f*(i+1));
                for(float s:{-1.f,1.f})
                    rod(shelf+V(sign*.24f,-.57f,.82f*s),shelf+V(-sign*.31f,0,.82f*s),.022,iron);
            }
        }
        for(float z:{-5.54f,-3.61f,1.61f,5.697f}){
            float x=sign*(z<-3?5.8f:5.43f);
            rod({x,.0,z},{x,31.99f,z},.077,0x92856f,Metal,10);
            for(float y=.38f;y<31.51f;y+=2.39f) {
                rod({x,y,z},{x,y+.092f,z},.096,iron,Metal,10);
                rod({x,y+.04f,z},{sign*6.04f,y+.04f,z},.031f,iron,Metal,6);
            }
        }
        // Exterior glazing beads, eaves, worn service ducts and drop wires.
        for(int edge=0;edge<2;edge++){
            if(edge) frame({sign*27.f,0,0},X*sign);
            else frame({0,0,sign*26},Z*sign);
            for(float side:{1.f,-1.f}){
                for(float d:{4.1f,12.47f,16.5f,26.21f}){
                    float x=side*d;
                    float y= d<15.f && !edge?31.5f:outside_level[edge?sign>0:side>0][edge?-side*sign>0:sign>0];
                    V a={x,3.52,.779};
                    rod(a,a+Y*(y-3.03f),.071f,0x857966,Metal,9);
                    rod(a+X*.142f,a+Y*(y-3.3f)+X*.142f,.037f,0x5b6a60,Metal,7);
                    for(float h=4.216f;h<y;h+=3.5f){
                        V branch={x,h,.779};
                        rod(branch,branch+Y*.095f,.098f,iron,Metal,7);
                        rod(branch,branch+V(.19,.214,-.398),.037f,iron);
                        if(h<9.f) cable(branch,branch+V(-1.3f,.67f,.133f),.43f,.017,wire);
                    }
                }
                for(float y:{4.12f,4.528f,12.51f,18.224f,21.52f,26.34f}){
                    V a={side*3.f,y,.54f};
                    for(int j=0;j<5;j++){
                        V b=a+V(side*4.72f,r(-.29,.31),r(-.11,.168));
                        cable(a,b,r(.14,.638),r(.017,.03),wire);
                        a=b;
                    }
                }
            }
            frame();
        }
        // Awnings on older rooftop workshops. Add ventilation and lived-in edges.
        for(float end:{1.f,-1.f}) {
            frame({8.03f*sign,top,16*end},Z*end);
            V cabin={sign*end*2.67f,0,.3f};
            V panel_base=cabin+V(0,1.395f,-2.349f);
            panel(panel_base,2.24,1.21,Glass,end>0?2:10,.86,white,-X);
            for(float x:{-1.134f,-.51f,.09f,.68f,1.134f})
                box(panel_base+V(x,0,-.028),{.039,1.347,.069},jade,Metal);
            box(panel_base-Y*.696f,{2.44,.096,.252},jade,Metal);
            box(panel_base+Y*.667f,{2.54,.11,.442},iron,Metal);
            for(float x:{-.801f,.745f})plant(panel_base+V(x,-.64,-.151),.72);
            rod(cabin+V(-1.342f,0,-2.435f),cabin+V(-1.342f,3.052f,-2.435f),.066f,rust,Metal,9);
            for(float s:{-.93f,.93f}){
                box(cabin+V(1.57f*s,1.691f,-.97f),{.087,1.794,1.12},jade,Metal);
                for(int j=0;j<10;j++)
                    box(cabin+V(1.64f*s,1.02f+.131f*j,-.97f),{.148,.052,1.01},0xbba78e,Metal);
            }
            V q=cabin+V(0,2.684f,.86);
            box(q+Y*.372f,{1.14,.78,.653},0x809595,Metal);
            rod(q+Y*.795f,q+Y*1.117f,.127f,iron,Metal,12);
            drum(q+Y*1.091f,.271f,.193f,tin,Metal,.26f);
            for(int j=-3;j<=3;j++)box(q+V(0,.417f+.073f*j,-.34),{.756,.035,.092},iron,Metal);
            for(float x:{-4.72f,4.72f}){
                antenna({x,0,r(-8.,-4.)},r(4.9,8.2));
                rod({x,.96,-8.7},{x,.96,8.77},.037f,0x706657);
                for(int j=0;j<=6;j++)
                    rod({x,.76f,-8.7f+j*2.91f},{x,1.14f,-8.7f+j*2.91f},.031f,iron,Metal,6);
            }
            frame();
        }
        tier=0;
    }
    // Small overhanging store signs with deliberately different heights, not
    // a centreline obstruction. Readable in both directions.
    for(int n=0;n<3;n++){
        float z=n==0?13.78f:(n==1?-8.38f:-18.4f);
        float x=n==0?-1.29f:1.04f;
        V q={x,n==1?3.51f:3.84f,z};
        float width=n==0?2.228f:1.79f;
        box(q,{width,.692,.138},0x4b3c32,Metal);
        int id=n==0?4:(n==1?6:8);
        for(float s:{-1.f,1.f}){
            panel(q+Z*s*.073f,width-.08f,.616,Board,id,.28f,white,s*X);
            rod(q+V(s*.398f*width,.29,0),q+V(s*.398f*width,.87,0),.021f,iron);
        }
        V support=q+Y*.86f;
        rod(support-X*(width*.51f),support+X*(width*.51f),.035f,iron);
        rod(support,support+X*(x<0?-1.87f:1.62f),.031f,iron);
        cable(support+X*.76f,q+V(-.84,.33,.02),.47,.013f);
    }
    for(float z:{20.21f,11.29f,-11.36f,-21.17f}){
        float span=z>0?2.84f:2.17f;
        for(int n=0;n<3;n++){
            V a={-span,4.472f+n*.084f,z-.092f*n};
            V b={span,4.082f+.131f*n,z+1.477f};
            cable(a,b,.825f-.087f*n,.011f+.004f*n,n==0?wire:iron,12);
        }
    }
    // Bridge braces, glazed wind breaks and service pipes.
    for(float y:{7.f,17.5f}){
        for(float s:{-1.f,1.f}){
            float z=3.12f+.989f*s;
            for(float x:{-4.52f,-1.46f,1.52f,4.468f}){
                V a={x,y+1.091f,z};
                box(a,{2.841,.091,.164},0x836b55,Timber);
                box(a+Y*1.246f,{2.864,.073,.104},0x446461,Redpaint);
                for(float u:{-.788f,.721f})
                    box(a+V(u,.684,.0),{.034,1.253,.077},iron,Metal);
                cable(a+V(-1.42,1.68,0),a+V(1.42,1.63,0),.315f,.019,wire);
                if((x<0)==(s>0)){
                    V shelf=a+Z*.105f*s;
                    box(shelf,{1.03,.068,.311},iron,Metal);
                    for(float u:{-.318f,.135f})plant(shelf+X*u,.65f);
                }
            }
            for(int k=0;k<3;k++){
                V a={-6.09f,y+2.734f-.103f*k,z-s*.105f};
                rod(a,a+X*12.18f,.041f,k==1?rust:tin,Metal,7);
                for(int n=0;n<7;n++)
                    rod(a+X*n*2,a+X*(n*2.f+.074f),.056f,iron,Metal,6);
            }
        }
    }
    frame();
}
