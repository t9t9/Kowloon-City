void kerb_and_stops(){
    frame();
    // Broken curbs, yellow lines and small storm gratings follow the new
    // property edges. Leave the through-axis and cross street clear.
    for(float s:{-1.f,1.f}){
        frame({56.14f*s,.034,0},X*s);
        for(int i=-8;i<=8;i++){
            if(!i)continue;
            V q={3.19f*i,0,0};
            box(q,{3.128,.088,.193},0x9a9688,Cement);
            for(float d:{.183f,.339f})box(q+V(0,-.013,d),{3.159,.014,.071},0xbf9551,Band);
            if(i%2)continue;
            box(q+V(0,-.023,.68),{.77,.021,.335},0x35332a,Metal);
            for(int j=-4;j<=4;j++)box(q+V(j*.078f,-.009,.68),{.027,.017,.322},0x736454,Band);
        }
        frame({0,.039f,28.07f*s},Z*s);
        for(int i:{-8,-7,-6,-5,5,6,7,8}){
            V q=X*(i*6.31f);
            box(q,{6.226,.078,.172},0x9e9b90,Cement);
            box(q+V(0,-.018,.535),{6.209,.018,.082},0xc4974a,Band);
        }
    }
    frame();
    for(float j:{1.f})for(int n=-5;n<=5;n++) {
        V p={61.f*j,.024f,n*.594f};
        box(p,{7.54,.017,.322},0xb9b6a4,Limewash);
    }
    // A minibus waiting in the recessed northbound bay.
    minibus({58.78,0,-13.6},1.588f);
    for(float z:{-19.2f,16.32f}){
        frame({55.99f,0,z},X);
        for(float x:{-1.14f,1.14f}){
            box({x,1.264,-.066},{.095,2.53,.098},iron,Band);
            box({x,.258,.096},{.092,.524,.546},iron,Metal);
        }
        box({0,.536,.085},{2.629,.134,.663},0x854f2b,Timber,true);
        box({0,2.55,.098},{2.924,.116,1.548},0x517975,Sheet);
        box({-.12,1.571,-.173},{1.86,1.38,.142},0x70867b,Metal);
        panel({-.125,1.571,-.091},1.78,1.29,Paper,1);
        tube({0,2.392,.32},1.04,0xffdd9a,1.3f,3.91f);
    }
    frame();
}
