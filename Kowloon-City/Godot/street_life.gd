extends Node3D

const NAMES := [
    "chinese-man-in-casual-clothes","chinese-woman-in-casual-clothes","man-holding-umbrella",
    "realistic-old-man","street-vendor-with-fruit-cart","old-man-sitting-on-bench","chinese-man-in-tang-suit",
    "man-in-raincoat","young-man-in-white-t-shirt","woman-with-shopping-bags",
    "bamboo-steamer","electric-table-fan","hand-truck","plain-cardboard-box","red-plastic-crate",
    "rice-cooker","classic-roadster-bicycle","mint-green-retro-scooter","potted-ficus-tree","banyan-tree"
]
var cache:Dictionary={}
var neighbors: Array[Node3D]=[]
var street_lamps:Array[OmniLight3D]=[]

func put(id:int,at:Vector3,h:float,angle:float,solid:=false):
    var item:=Node3D.new()
    add_child(item)
    if not cache.has(id):cache[id]=load("res://props/"+NAMES[id]+".glb")
    var model:Node3D=cache[id].instantiate()
    item.add_child(model)
    var combined:=AABB()
    var first:=true
    for part in model.find_children("*","MeshInstance3D",true,false):
        var aabb:AABB=part.global_transform*part.get_aabb()
        combined=aabb if first else combined.merge(aabb)
        first=false
        part.visibility_range_end=144 if id==19 else ((93 if id<10 else 65) if at.x < -45. or at.z>38. else (43 if id<10 else 28))
        part.visibility_range_end_margin=4
        part.lod_bias=1.65
        if id<10 and id!=4:
            var m:=ShaderMaterial.new()
            m.shader=preload("res://neighbor.gdshader")
            var surf:StandardMaterial3D=part.get_active_material(0)
            m.set_shader_parameter("cloth",surf.albedo_texture)
            m.set_shader_parameter("details",surf.normal_texture)
            m.set_shader_parameter("orm",surf.roughness_texture)
            m.set_shader_parameter("phase",float(id)*2.479)
            m.set_shader_parameter("glance",.0 if id==2 else .91)
            part.material_override=m
    var scale_factor:=h/combined.size.y
    var center:=combined.get_center()
    model.scale*=scale_factor
    model.position=-Vector3(center.x,combined.position.y,center.z)*scale_factor
    item.position=at
    item.rotation_degrees.y=angle
    if id<10: neighbors.append(item)
    if solid:
        var body:=StaticBody3D.new()
        var shape:=CollisionShape3D.new()
        if id in [0,1,2,3,6,7,8,9]:
            var capsule:=CapsuleShape3D.new()
            capsule.radius=.22
            capsule.height=minf(1.72,h)
            shape.shape=capsule
        else:
            var box:=BoxShape3D.new()
            box.size=combined.size*scale_factor*Vector3(.85,.96,.84)
            if id==19:box.size=Vector3(1.68,h,1.68)
            shape.shape=box
        shape.position.y=h*.5
        body.add_child(shape)
        item.add_child(body)
    return item

func ground_residents(start:int,terrain:PackedVector3Array,paving:PackedVector3Array):
    var ground:=TriangleMesh.new()
    var faces:=terrain.duplicate()
    faces.append_array(paving)
    if not ground.create_from_faces(faces):
        push_error("Cannot build pedestrian ground surface")
        return
    for i in range(start,neighbors.size()):
        var person:=neighbors[i]
        var lift:float=-INF
        # Sample both soles in world space, including toes and heels on slopes.
        # Move the parent so the capsule stays aligned with the model.
        for part in person.find_children("*","MeshInstance3D",true,false):
            var transform_world:Transform3D=part.global_transform
            for surface in part.mesh.get_surface_count():
                var vertices:PackedVector3Array=part.mesh.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX]
                for vertex in vertices:
                    var p:=transform_world*vertex
                    if p.y>person.global_position.y+.055:continue
                    var hit:=ground.intersect_segment(p+Vector3.UP,p+Vector3.DOWN)
                    if not hit.is_empty():
                        lift=maxf(lift,hit.position.y-p.y)
        if not is_finite(lift):
            push_error("Missing pedestrian ground at %s"%person.position)
            continue
        person.position.y+=lift+.002
        if OS.get_cmdline_user_args().has("--verify"):
            print("SOLE ",person.position," correction ",lift+.002)

func setup(terrain:PackedVector3Array,paving:PackedVector3Array):
    # Display cases, porters, and a customer in the lee of the awning.
    put(8,Vector3(-3.98,.04,24.19),1.70,81,true)
    put(0,Vector3(3.92,.04,18.22),1.72,-88,true)
    put(1,Vector3(1.83,.04,18.12),1.56,103,true)
    put(9,Vector3(-1.81,.04,12.83),1.62,-102,true)
    put(6,Vector3(-3.98,.04,13.63),1.72,92,true)
    put(4,Vector3(3.67,.04,-1.36),2.08,9,true)
    put(3,Vector3(2.53,.04,-.86),1.67,131,true)
    put(5,Vector3(-3.78,.04,-5.28),1.31,-8,true)
    put(7,Vector3(-1.48,.04,-14.05),1.74,-83,true)
    put(2,Vector3(3.94,.04,27.76),2.24,12,true)
    for spec in [[Vector3(3.35,2.15,-1.46),Color("ffd388")],[Vector3(-4.32,2.52,-4.84),Color("ffb56a")]]:
        var light:=OmniLight3D.new()
        light.position=spec[0]
        light.light_color=spec[1]
        light.omni_range=3.9
        light.light_energy=2.15
        light.shadow_enabled=true
        light.shadow_normal_bias=.083
        add_child(light)
        street_lamps.append(light)
    # Work surfaces and bundles. Keep display counters and the entrance route clear.
    put(10,Vector3(-3.04,1.03,23.87),.29,0)
    put(11,Vector3(-2.99,1.03,19.94),.61,67)
    put(11,Vector3(3.06,1.03,22.12),.67,-85)
    put(11,Vector3(-4.35,1.08,6.64),.62,64)
    put(15,Vector3(3.09,1.03,19.27),.35,-80)
    put(10,Vector3(3.01,1.03,18.11),.42,11)
    put(12,Vector3(2.25,.04,15.32),1.42,-94,true)
    put(12,Vector3(-13.47,.04,-1.4),1.33,56,true)
    put(12,Vector3(-5.38,.04,5.24),1.22,136,true)
    put(16,Vector3(-2.04,.04,16.36),1.12,11,true)
    put(16,Vector3(-4.43,.04,5.37),1.12,87,true)
    put(16,Vector3(-5.23,.04,-2.14),1.15,-10,true)
    put(17,Vector3(-5.58,.04,27.22),1.30,83,true)
    put(17,Vector3(24,.04,-.80),1.29,85,true)
    for p in [Vector3(-1.96,.04,19.64),Vector3(2.12,.04,10.5),Vector3(-3.51,.04,4.98),Vector3(-1.45,.04,-11.33),Vector3(13.51,.04,6.76),Vector3(5.22,31.52,11.05)]:
        put(14,p,.324,90,true)
        put(14,p+Vector3.UP*.33,.324,96)
    for p in [Vector3(-5.37,.04,1.36),Vector3(1.72,.04,7.14),Vector3(14.93,.04,3.24),Vector3(-15.48,.04,18.98),Vector3(1.63,.04,-22.8)]:
        put(13,p,.51,22,true)
        put(13,p+Vector3.UP*.515,.42,-3)
    for p in [Vector3(-2.03,.04,9.93),Vector3(1.64,.04,26.86),Vector3(5.4,.04,4.88),Vector3(-5.42,.04,-.9),Vector3(6.7,7.02,5.13),Vector3(-6.8,17.52,5.24)]:
        put(18,p,1.45,71)
    for k in [0,2,5,8]:
        for side in [-1.,1.]:
            put(11,Vector3(12.42*side,k*3.5+.896,-2.77),.58,-41*side)
            put(15,Vector3(10.47*side,k*3.5+.897,-2.8),.35,24*side)
            put(13,Vector3(11.05*side,k*3.5,3.81),.47,9)
    # Open courts and street corners. Keep the through route clear.
    for s in [-1.,1.]:
        put(16,Vector3(s*44.31,.052,3.75),1.09,-87*s,true)
        put(12,Vector3(s*33.55,.05,-7.31),1.37,15*s,true)
        put(17,Vector3(s*49.24,.04,27.42),1.32,-18*s,true)
        put(18,Vector3(s*44.76,.05,-5.46),1.54,29*s)
        put(14,Vector3(s*32.13,.045,4.48),.34,86*s,true)
        put(14,Vector3(s*32.13,.385,4.48),.34,87*s)
        put(10,Vector3(s*38.13,.05,7.41),.44,56*s)
    var first_outdoor:=neighbors.size()
    put(9,Vector3(41.62,.045,5.49),1.61,-154,true)
    put(6,Vector3(34.78,.045,-5.43),1.66,179,true)
    put(2,Vector3(-36.27,.045,4.17),2.16,-22,true)
    put(8,Vector3(-42.07,.045,-5.88),1.63,146,true)
    put(7,Vector3(55.64,.04,-4.15),1.79,67,true)
    # The west lot is open to pedestrians. Place people in small groups at
    # different distances, with a clear line to the entrance and to the park.
    put(8,Vector3(-58.7,.02,29.85),1.73,130,true)
    put(1,Vector3(-59.91,.017,30.6),1.6,-63,true)
    put(0,Vector3(-52.42,.017,35.6),1.69,149,true)
    put(16,Vector3(-51.96,.021,35.82),1.1,30,true)
    put(9,Vector3(-65.14,-.044,33.46),1.59,35,true)
    put(3,Vector3(-68.42,-.04,37.10),1.63,-161,true)
    put(16,Vector3(-65.2,.01,39.38),1.08,-31,true)
    put(8,Vector3(-71.61,-.04,40.83),1.72,133,true)
    put(6,Vector3(-42.1,.022,37.46),1.64,-135,true)
    put(9,Vector3(-13.67,.023,43.57),1.61,110,true)
    put(8,Vector3(-2.39,.034,58.61),1.68,25,true)
    put(1,Vector3(16.41,.01,44.12),1.6,74,true)
    put(0,Vector3(57.7,.03,56.3),1.73,-19,true)
    put(6,Vector3(56.44,.03,59.48),1.7,143,true)
    put(2,Vector3(69.32,.012,7.72),2.16,98,true)
    ground_residents(first_outdoor,terrain,paving)
    put(16,Vector3(41.43,.02,55.82),1.16,19,true)
    for p in [Vector3(66.91,0,-39.47),Vector3(-30.21,0,-39.72)]:
        put(19,p,5.86,36,true)
