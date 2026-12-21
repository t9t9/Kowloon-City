extends Node3D

var g
var showers:=Node3D.new()
var vapor:Array[MeshInstance3D]=[]
var rng:=RandomNumberGenerator.new()

func setup(game,sources:Array):
    g=game
    rng.seed=1992
    add_child(showers)
    var mat:=ShaderMaterial.new()
    mat.shader=preload("res://steam.gdshader")
    var plane:=QuadMesh.new()
    plane.size=Vector2(1.17,1.31)
    plane.material=mat
    for point in sources:
        var v:=MeshInstance3D.new()
        v.position=point+Vector3.UP*.603
        v.mesh=plane
        v.cast_shadow=GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
        add_child(v)
        vapor.append(v)
    # Bounded emitter volumes stop at roofs, covered passages, the footbridges
    # and the actual edges of the market awnings.
    rain(Vector3(-1.33,.06,6),Vector3(2.66,20,20),2210)
    # Narrow curtains of run-off immediately beyond the edges of the awnings.
    for s in [-1.,1.]:
        rain(Vector3(s*1.35-.09,.055,6.15),Vector3(.18,2.89,19.7),134)
        rain(Vector3(s*.66-.087,.055,-25.8),Vector3(.18,2.89,19.4),91)
        splash(Vector3(s*1.35,.043,16),Vector2(.19,19.8),390)
        splash(Vector3(s*.65,.043,-16),Vector2(.22,19.8),303)
    splash(Vector3(0,.041,16),Vector2(2.62,19.93),815)
    splash(Vector3(0,.041,-2),Vector2(11.42,7.55),671)
    splash(Vector3(0,.015,32.8),Vector2(44.,7.2),1588)
    for s in [-1.,1.]:
        splash(Vector3(s*8.1,31.519,16),Vector2(9.45,18.93),593)
    # Local layers of backlit vapour between the lamps, kept off the lens.
    veil(Vector3(-1.37,.89,17.71),Vector2(2.67,2.32),"b9ae97",.062)
    veil(Vector3(1.21,2.16,10.48),Vector2(3.1,3.32),"a8c1c7",.066)
    veil(Vector3(.26,2.75,3.68),Vector2(6.7,6.38),"81a1b3",.106)
    veil(Vector3(-2.95,4.15,-3.97),Vector2(6.34,7.71),"a0b8bb",.085)
    veil(Vector3(.31,1.41,-12.62),Vector2(3.87,3.84),"a7b8b3",.082)
    veil(Vector3(-14.52,1.73,2.8),Vector2(3.27,3.39),"8bbab0",.119)
    for s in [-1.,1.]:
        veil(Vector3(s*17,2.38,31),Vector2(12.4,6.4),"a0b2be",.112)
    rain(Vector3(-.74,.06,-26),Vector3(1.48,20,20),870)
    rain(Vector3(-5.51,.06,-5.82),Vector3(11.02,29.8,7.65),1940)
    rain(Vector3(-5.51,.06,4.42),Vector3(11.02,29.8,1.46),363)
    rain(Vector3(-28,31.56,-26),Vector3(56,13,52),4500)
    # Outer emitters stop at the new housing and follow the accessible lots.
    rain(Vector3(-109,.06,-26),Vector3(38,24,61),4690)
    rain(Vector3(-109,.04,40.8),Vector3(80,23,64),8760)
    rain(Vector3(-29,.07,40.8),Vector3(116,28,64),10796)
    rain(Vector3(70,.06,-35.7),Vector3(5.42,25,71),1100)
    splash(Vector3(64.7,.058,58.8),Vector2(35,30),930)
    for s in [-1,1]:
        rain(Vector3(-72,.06,27.21 if s>0 else -41),Vector3(144,27,13.8),5274)
        rain(Vector3(55.82 if s>0 else -71,.06,-26.5),Vector3(15.1,27,53),2400)
        rain(Vector3(32.57 if s>0 else -44.21,.06,-7.03),Vector3(11.64,38,14.06),1740)
        splash(Vector3(s*38.4,.051,0),Vector2(11.81,14.15),990)
        for end in [-1,1]:
            rain(Vector3(28.26 if s>0 else -29.76,.06,8.63 if end>0 else -26),Vector3(1.5,31,17.36),320)

func rain(p:Vector3,ext:Vector3,n:int):
    var m:=ShaderMaterial.new()
    m.shader=preload("res://rain.gdshader")
    m.set_shader_parameter("height",ext.y)
    m.set_shader_parameter("rain_alpha",.54 if ext.y<3. else .395)
    var mesh:=ArrayMesh.new()
    var a:=[]
    a.resize(Mesh.ARRAY_MAX)
    var points:=PackedVector3Array()
    var colors:=PackedColorArray()
    var uvs:=PackedVector2Array()
    var indices:=PackedInt32Array()
    for j in n:
        var center:=Vector3(rng.randf()*maxf(.1,ext.x-.045*ext.y),0,rng.randf()*ext.z)
        var length:=rng.randf_range(.109,.244)
        var direction:=Vector3(-.045,1,0)*length
        var width:=Vector3.RIGHT.rotated(Vector3.UP,rng.randf()*PI)*rng.randf_range(.0035,.0086)
        var c:=Color(rng.randf(),rng.randf(),rng.randf_range(.38,1.))
        var i:=points.size()
        points.append_array(PackedVector3Array([center-width,center+width,center+width+direction,center-width+direction]))
        uvs.append_array(PackedVector2Array([Vector2.ZERO,Vector2.RIGHT,Vector2.ONE,Vector2.DOWN]))
        indices.append_array(PackedInt32Array([i,i+1,i+2,i,i+2,i+3]))
        for k in 4:colors.append(c)
    a[Mesh.ARRAY_VERTEX]=points
    a[Mesh.ARRAY_TEX_UV]=uvs
    a[Mesh.ARRAY_COLOR]=colors
    a[Mesh.ARRAY_INDEX]=indices
    mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES,a)
    var instance:=MeshInstance3D.new()
    instance.position=p
    instance.mesh=mesh
    instance.custom_aabb=AABB(Vector3.ZERO,ext)
    instance.material_override=m
    instance.cast_shadow=GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
    showers.add_child(instance)

func veil(at:Vector3,size:Vector2,shade:String,amount:float):
    var mesh:=QuadMesh.new()
    mesh.size=size
    var m:=ShaderMaterial.new()
    m.shader=preload("res://mist.gdshader")
    m.set_shader_parameter("hue",Color(shade))
    m.set_shader_parameter("amount",amount)
    m.set_shader_parameter("drift",rng.randf()*12.)
    var v:=MeshInstance3D.new()
    v.mesh=mesh
    v.material_override=m
    v.cast_shadow=GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
    v.position=at
    showers.add_child(v)
    vapor.append(v)

func splash(at:Vector3,extent:Vector2,count:int):
    var array:=[]
    array.resize(Mesh.ARRAY_MAX)
    var pos:=PackedVector3Array()
    var col:=PackedColorArray()
    var uv:=PackedVector2Array()
    var idx:=PackedInt32Array()
    for j in count:
        var center:=Vector3((rng.randf()-.5)*extent.x,0,(rng.randf()-.5)*extent.y)
        var offset:=rng.randf()
        for particle in 3:
            var i:=pos.size()
            var data:=Color(offset,rng.randf(),.28+.72*offset)
            for corner in 4:
                pos.append(center)
                col.append(data)
            uv.append_array(PackedVector2Array([Vector2.ZERO,Vector2.RIGHT,Vector2.ONE,Vector2.DOWN]))
            idx.append_array(PackedInt32Array([i,i+1,i+2,i,i+2,i+3]))
    array[Mesh.ARRAY_VERTEX]=pos
    array[Mesh.ARRAY_COLOR]=col
    array[Mesh.ARRAY_TEX_UV]=uv
    array[Mesh.ARRAY_INDEX]=idx
    var mesh:=ArrayMesh.new()
    mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES,array)
    var layer:=MeshInstance3D.new()
    layer.mesh=mesh
    layer.position=at
    layer.custom_aabb=AABB(Vector3(-extent.x*.5-.2,0,-extent.y*.5-.2),Vector3(extent.x+.4,.21,extent.y+.4))
    layer.cast_shadow=GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
    layer.visibility_range_end=23.
    var m:=ShaderMaterial.new()
    m.shader=preload("res://splash.gdshader")
    layer.material_override=m
    showers.add_child(layer)

func _process(_dt):
    showers.visible=g.light.raining
    for v in vapor:
        var delta:Vector3=g.camera.global_position-v.position
        v.rotation.y=atan2(delta.x,delta.z)
