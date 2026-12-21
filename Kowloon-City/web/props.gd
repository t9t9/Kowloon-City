extends SceneTree
func _initialize():work.call_deferred()
func work():
    var g=Node3D.new()
    root.add_child(g)
    var world=WalledCity.new().construct(g)
    var life=preload("res://street_life.gd").new()
    root.add_child(life)
    life.setup(world.terrain,world.paving)
    var items=[]
    for obj in life.get_children():
        if obj is OmniLight3D or not obj.get_child_count():continue
        var part=obj.get_child(0)
        var key=part.scene_file_path.get_file().get_basename()
        if not key:continue
        var a=obj.position
        var h=0.
        for mesh in part.find_children("*","MeshInstance3D",true,false):
            h=max(h,(mesh.global_transform*mesh.get_aabb()).size.y)
        items.append([key,a.x,a.y,a.z,h,obj.rotation.y,obj.get_child_count()>1])
    FileAccess.open("res://../build/webraw/people.json",FileAccess.WRITE).store_string(JSON.stringify(items))
    print("ITEMS ",items.size())
    quit()
