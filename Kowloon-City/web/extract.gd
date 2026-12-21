extends SceneTree
var out="res://../build/webraw/"
func v(p):return [p.x,p.y,p.z]
func _initialize():
    var root3=Node3D.new()
    var api=WalledCity.new()
    var world=api.construct(root3)
    var info={"boxes":[],"lamps":[],"steam":[],"parts":[]}
    for b in root3.get_children():
        var t=b.transform
        info.boxes.append(v(t.origin)+v(b.get_child(0).shape.size)+v(t.basis.x)+v(t.basis.y)+v(t.basis.z))
    for l in world.lights:
        info.lamps.append(v(l[0])+[l[1].r,l[1].g,l[1].b,l[2],l[3]])
    for p in world.steam:info.steam.append(v(p))
    var f=FileAccess.open(out+"terrain",FileAccess.WRITE)
    f.store_buffer(world.terrain.to_byte_array())
    f.close()
    var far=api.update_detail(Vector3(1000,1000,1000),1.)
    var medium=api.update_detail(Vector3(0.,0.,0.),1000.)
    var mask={}
    for i in far:
        if i<0: mask[-i-1]=1
    var count=world.sections.size()
    world.sections.append_array(world.airframe)
    f=FileAccess.open(out+"mesh",FileAccess.WRITE)
    for i in world.sections.size():
        var a=world.sections[i].surface_get_arrays(0)
        var kind=4 if i>=count else (3 if i>=world.spray_start else (2 if i>=world.cloth_start else (1 if i>=world.window_start else 0)))
        info.parts.append([a[0].size(),a[12].size(),kind,mask.get(i,0)])
        for k in [0,1,3,4,5,12]:
            if a[k]!=null:f.store_buffer(a[k].to_byte_array())
            else:print("MISSING ",i," ",k)
    f.close()
    var j=FileAccess.open(out+"scene.json",FileAccess.WRITE)
    j.store_string(JSON.stringify(info))
    j.close()
    print("DONE ",count, " ",mask.size())
    root3.free()
    quit()
