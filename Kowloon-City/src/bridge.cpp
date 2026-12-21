#include "district.hpp"
#include "airliner.hpp"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/godot.hpp>

namespace kc {
struct Velocity {float x,y,z;};
extern "C" Velocity walk_step(Velocity,float,float,uint32_t,float);
class WalledCity : public godot::RefCounted {
    GDCLASS(WalledCity,godot::RefCounted)
    struct Cell {godot::AABB bounds; int detail; uint8_t last;};
    std::vector<Cell> cells;
    gamegpt::ThreeLevelLOD lod{{24.f,50.f},.09f};
protected:
    static void _bind_methods(){
        godot::ClassDB::bind_method(godot::D_METHOD("construct","root"), &WalledCity::construct);
        godot::ClassDB::bind_method(godot::D_METHOD("update_detail","eye","scale"),&WalledCity::update_detail);
        godot::ClassDB::bind_method(godot::D_METHOD("walk","actor","direction","flags","dt"), &WalledCity::walk);
    }
public:
    godot::Dictionary construct(godot::Node3D* root){
        godot::Dictionary data;
        ERR_FAIL_COND_V(!root || cells.size(),data);
        District city;
        city.build(root);
        city.bake_ambient();
        godot::UtilityFunctions::print("ARCHITECTURE new parcels ",city.blocks," | facade bays ",city.bays_total,
             " | galleries ",city.verandas," | window AC ",city.compressors,
             " | drying racks ",city.washloads," | new rooftop structures ",city.headhouses);
        godot::Array meshes,lamps,steam;
        // Thin paving and court surfaces sit above the physics terrain.
        // Use the renderer's triangle split for placement without adding colliders.
        godot::PackedVector3Array paving;
        for(const auto& [key,section]:city.sections){
            if(key[0]!=0) continue;
            for(size_t i=0;i<section.faces.size();++i){
                const auto material=section.faces[i].parameters.x;
                if(material!=PathStone && material!=Pavement && material!=Street && material!=Yard) continue;
                const auto* v=&section.verts[4*i];
                if(v->n.y<.7f || v->p.y<-.5f || v->p.y>.5f) continue;
                for(int j:{0,1,2,0,2,3}) paving.push_back(v[j].p);
            }
        }
        data["paving"]=paving;
        int faces=0;
        auto emit_sections=[&](auto& source,int sides=1){
        for(auto& [id,section]:source){
            if(section.verts.empty()) continue;
            faces+=int(section.faces.size())*sides;
            auto mesh=section.finish();
            meshes.push_back(mesh);
            cells.push_back({mesh->get_aabb(), id[0],gamegpt::ThreeLevelLOD::unset});
            section={};
        }
        };
        emit_sections(city.sections);
        data["window_start"]=meshes.size();
        int before_windows=faces;
        emit_sections(city.windows);
        godot::UtilityFunctions::print("WINDOWS ",faces-before_windows," apertures / ",city.shop_panes,
                " retail / ",city.windows.size()," batches");
        data["cloth_start"]=meshes.size();
        int before_cloth=faces;
        emit_sections(city.cloth,2);
        godot::UtilityFunctions::print("LAUNDRY ",city.cloth.size()," batches / ",2*(faces-before_cloth)," triangles");
        data["spray_start"]=meshes.size();
        emit_sections(city.sprays);
        for(auto& l:city.lamps){
            godot::Array item;
            item.push_back(l.pos);item.push_back(color(l.hue));
            item.push_back(l.power);item.push_back(l.radius);item.push_back(l.cast);
            lamps.push_back(item);
        }
        for(auto& v:city.steam) steam.push_back(v);
        Airliner aircraft;
        aircraft.make();
        godot::Array airframe;
        for(auto& [bucket,section]:aircraft.sections)
            if(!section.verts.empty()) airframe.push_back(section.finish());
        data["airframe"]=airframe;
        data["terrain"]=city.ground_faces;
        godot::UtilityFunctions::print("DISTRICT terrain triangles ",city.ground_faces.size()/3,
            " | estate wings ",city.slabs," | trees ",city.tree_count," | paths ",city.walks);
        data["sections"]=meshes; data["lights"]=lamps; data["steam"]=steam;
        data["triangles"]=2*faces; data["colliders"]=city.colliders;
        return data;
    }
    // Refresh only nodes which cross a threshold. Distance to box, not center,
    // so no pop on large shopfronts or when standing close to one end of a duct.
    godot::PackedInt32Array update_detail(V eye,double scale) {
        godot::PackedInt32Array changed;
        for(int i=0;i<int(cells.size());i++) {
            auto &cell=cells[i];
            if (!cell.detail)continue;
            V p=eye.clamp(cell.bounds.position,cell.bounds.get_end());
            uint8_t level=lod.select(eye.distance_squared_to(p),float(scale),cell.last);
            uint8_t cutoff=uint8_t(3-cell.detail);
            if(cell.last==255 || (cell.last<cutoff)!=(level<cutoff))changed.push_back(level<cutoff?i+1:-i-1);
            cell.last=level;
        }
        return changed;
    }
    V walk(godot::CharacterBody3D *actor,V direction,int flags,double dt) {
        ERR_FAIL_NULL_V(actor,V());
        V v=actor->get_velocity();
        Velocity out=walk_step({v.x,v.y,v.z},direction.x,direction.z,flags|(actor->is_on_floor()?1:0),float(dt));
        actor->set_velocity({out.x,out.y,out.z});
        actor->move_and_slide();
        return actor->get_real_velocity();
    }
};
void initialize(godot::ModuleInitializationLevel level) {
    if(level==godot::MODULE_INITIALIZATION_LEVEL_SCENE) GDREGISTER_CLASS(WalledCity);
}
void terminate(godot::ModuleInitializationLevel){}
}
extern "C" GDExtensionBool GDE_EXPORT kowloon_init(GDExtensionInterfaceGetProcAddress p,
    GDExtensionClassLibraryPtr library,GDExtensionInitialization *init){
    godot::GDExtensionBinding::InitObject binding(p,library,init);
    binding.register_initializer(kc::initialize);
    binding.register_terminator(kc::terminate);
    binding.set_minimum_library_initialization_level(godot::MODULE_INITIALIZATION_LEVEL_SCENE);
    return binding.init();
}
