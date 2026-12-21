extends SceneTree
func _initialize():
    call_deferred("showcase")
func showcase():
    var sky:=WorldEnvironment.new()
    sky.environment=Environment.new()
    sky.environment.background_mode=Environment.BG_COLOR
    sky.environment.background_color=Color(.42,.42,.42)
    sky.environment.ambient_light_source=Environment.AMBIENT_SOURCE_COLOR
    sky.environment.ambient_light_color=Color.WHITE
    sky.environment.ambient_light_energy=.8
    root.add_child(sky)
    var sun:=DirectionalLight3D.new()
    root.add_child(sun)
    sun.rotation_degrees=Vector3(-34,-24,0)
    var cam:=Camera3D.new()
    root.add_child(cam)
    cam.projection=Camera3D.PROJECTION_ORTHOGONAL
    cam.size=6.2
    cam.position=Vector3(0,2.51,12)
    var list:="chinese-man-in-casual-clothes chinese-woman-in-casual-clothes man-holding-umbrella realistic-old-man street-vendor-with-fruit-cart old-man-sitting-on-bench chinese-man-in-tang-suit man-in-raincoat young-man-in-white-t-shirt woman-with-shopping-bags bamboo-steamer electric-table-fan hand-truck plain-cardboard-box red-plastic-crate rice-cooker classic-roadster-bicycle mint-green-retro-scooter potted-ficus-tree banyan-tree".split(" ")
    for i in list.size():
        var model=load("res://props/"+list[i]+".glb").instantiate()
        root.add_child(model)
        var bounds:=AABB()
        var empty:=true
        for child in model.find_children("*","MeshInstance3D",true,false):
            var b:AABB=child.global_transform*child.get_aabb()
            if empty:bounds=b
            else:bounds=bounds.merge(b)
            empty=false
        var ratio:=minf(1.76/bounds.size.y,1.96/bounds.size.x)
        print(i," ",list[i]," ",bounds)
        model.scale*=ratio
        model.position=Vector3(2.06*(i%5-2),4.01-2.*floori(i/5.0),0)-Vector3(bounds.get_center().x,bounds.position.y,bounds.get_center().z)*ratio
        if i==14:
            for j in 12:await RenderingServer.frame_post_draw
            root.get_texture().get_image().save_png(ProjectSettings.globalize_path("res://../build/studio.png"))
            for item in root.get_children():
                if item is Node3D and item!=cam and item!=sun and item!=sky:item.visible=false
        if i>=15:model.position.y+=4.
    for j in 12:await RenderingServer.frame_post_draw
    root.get_texture().get_image().save_png(ProjectSettings.globalize_path("res://../build/studio2.png"))
    quit()
