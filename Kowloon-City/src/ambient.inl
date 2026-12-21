// Two resolutions keep the contact shading under canopies and on the
// terraces while resolving narrow window reveals in the crowded centre.
void bake_ambient() {
    using Mesh=gamegpt::SurfaceBatch;
    gamegpt::VoxelAO core({-62,-2,-39},{62,47,39},.148f);
    gamegpt::VoxelAO edge({-122,-4,-117},{143,62,120},.39f);
    std::vector<Mesh*> meshes;
    for(auto* group:{&sections,&windows})for(auto& [key,mesh]:*group){
        meshes.push_back(&mesh);
        if(key[0]>1)continue;
        for(size_t i=0;i<mesh.faces.size();i++){
            auto m=int(mesh.faces[i].parameters.x);
            if(m==Glow || m==Sign || m==Foliage || m==CanopyLeaf || m==Rag || m==Ridgetop) continue;
            const auto* v=&mesh.verts[4*i];
            const auto& p=v->p;
            uint8_t weight=m==Glass||m==Sash||shop_glass(Mat(m))?154:246;
            if(fabsf(p.x)<65.f && fabsf(p.z)<44.f)core.add(v,weight);
            if(fabsf(p.x)>54.f || fabsf(p.z)>30.f)edge.add(v,weight);
        }
    }
    for(auto& item:cloth)item.second.shade([&](V p,V n){
        const auto& field=core.covers(p)?core:edge;
        return field.visibility(p,n)*(1.f/255.f);
    });
    gamegpt::bake_accessibility(meshes,[&](const Mesh::Vertex* v,const Mesh::Face& f,uint8_t* out) {
        int m=int(f.parameters.x);
        if(m==Glow || m==Sign || m==Ridgetop || m==CanopyLeaf){
            std::fill(out,out+4,255);
            return;
        }
        V center=(v[0].p+v[1].p+v[2].p+v[3].p)*.25f;
        const auto& field=core.covers(center)?core:edge;
        float span=std::max((v[0].p-v[2].p).length_squared(),(v[1].p-v[3].p).length_squared());
        int mid=field.visibility(center,v->n);
        if(span<.094f){
            std::fill(out,out+4,uint8_t(mid));
            return;
        }
        // On large slabs avoid stretching dark wall contacts across the roof.
        float fade=std::clamp(1.14f-span*.037f,.12f,1.f);
        for(int k=0;k<4;k++){
            V point=v[k].p.lerp(center,.057f);
            int corner=field.visibility(point,v[k].n);
            out[k]=uint8_t(255.f-fade*(255.f-(corner*.83f+mid*.17f)));
        }
    });
}

