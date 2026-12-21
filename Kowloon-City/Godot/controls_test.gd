extends Node
var g
var failures:=0

func key(code:Key,pressed:=true,shift:=false):
    var e:=InputEventKey.new()
    e.physical_keycode=code
    e.keycode=code
    e.shift_pressed=shift
    e.pressed=pressed
    Input.parse_input_event(e)
    Input.flush_buffered_events()

func check(value:bool,title:String):
    print("OK " if value else "FAIL ",title," @ ",Time.get_ticks_msec()," ms  ",Engine.get_frames_drawn()," frames")
    if not value:failures+=1

func press(code:Key):
    key(code)
    await get_tree().process_frame
    key(code,false)
    for i in 3:await get_tree().process_frame

func change(code:Key):
    await press(code)
    for i in 48:
        if not g.profile_queued:break
        await RenderingServer.frame_post_draw
    for i in 24:await RenderingServer.frame_post_draw
    check(not g.profile_queued,"profile applied")
    var frame:Image=g.get_viewport().get_texture().get_image()
    frame.resize(16,9,Image.INTERPOLATE_LANCZOS)
    var light_peak:=0.
    for y in 9:
        for x in 16:
            light_peak=maxf(light_peak,frame.get_pixel(x,y).get_luminance())
    check(light_peak>.085,"profile image")

func button(index: MouseButton, down: bool):
    var e:=InputEventMouseButton.new()
    e.position=Vector2(400,280)
    e.button_index=index
    e.pressed=down
    e.factor=1.
    Input.parse_input_event(e)
    Input.flush_buffered_events()

func scroll(index: MouseButton):
    button(index,true)
    button(index,false)

func motion(delta: Vector2):
    var e:=InputEventMouseMotion.new()
    e.screen_relative=delta
    e.relative=delta
    Input.parse_input_event(e)
    Input.flush_buffered_events()

func camera_test(label: String):
    var c:Camera3D=g.camera
    var start:=c.global_transform
    var fov:=c.fov
    var target:Vector3=g.inspection.pivot
    var radius:=start.origin.distance_to(target)
    motion(Vector2(-110,-72))
    var ok:=start.is_equal_approx(c.global_transform)
    scroll(MOUSE_BUTTON_WHEEL_UP)
    ok=ok and c.fov<fov and start.is_equal_approx(c.global_transform)
    var zoom:=c.fov
    button(MOUSE_BUTTON_LEFT,true)
    motion(Vector2(24,9))
    button(MOUSE_BUTTON_LEFT,false)
    var moved:=c.global_transform
    var center:Vector3=g.inspection.pivot
    ok=ok and moved.basis.is_equal_approx(start.basis) and moved.origin.distance_to(start.origin)>.01
    ok=ok and (moved.origin-start.origin).distance_to(center-target)<.001
    button(MOUSE_BUTTON_RIGHT,true)
    motion(Vector2(-60,19))
    button(MOUSE_BUTTON_RIGHT,false)
    var end:=c.global_transform
    ok=ok and end.origin.distance_to(moved.origin)>.01 and g.inspection.pivot==center
    ok=ok and absf(end.origin.distance_to(center)-radius)<.002
    ok=ok and (-end.basis.z).dot(end.origin.direction_to(center))>.99999
    motion(Vector2(80,-57))
    ok=ok and end.is_equal_approx(c.global_transform) and is_equal_approx(c.fov,zoom)
    scroll(MOUSE_BUTTON_WHEEL_DOWN)
    check(ok and is_equal_approx(c.fov,fov),label+" wheel / pan / orbit / release")
    for i in 40:scroll(MOUSE_BUTTON_WHEEL_UP)
    var at_limit:bool=is_equal_approx(c.fov,2.) and end.is_equal_approx(c.global_transform) and g.inspection.pivot==center
    scroll(MOUSE_BUTTON_WHEEL_DOWN)
    check(at_limit and c.fov>2. and c.fov<3.,label+" 2 degree zoom / reverse")
    c.fov=fov
    g.detail(true)

func all_views():
    var pos:Vector3=g.actor.position
    var rot:Vector2=Vector2(g.yaw,g.pitch)
    await press(KEY_V)
    camera_test("V")
    button(MOUSE_BUTTON_LEFT,true)
    await press(KEY_TAB)
    var frozen:Transform3D=g.camera.global_transform
    motion(Vector2(85,33))
    scroll(MOUSE_BUTTON_WHEEL_UP)
    await press(KEY_TAB)
    motion(Vector2(-53,40))
    button(MOUSE_BUTTON_LEFT,false)
    check(frozen.is_equal_approx(g.camera.global_transform) and is_equal_approx(g.camera.fov,47.5),"pause cancels drag")
    for i in g.Architecture.VIEWS.size():
        var code:=KEY_C if i<g.Architecture.EXTERIOR else KEY_B
        key(code)
        key(code,false)
        if g.study!=i:
            check(false,"preset sequence")
            return
        camera_test(("C" if code==KEY_C else "B")+str(i+1))
    await press(KEY_V)
    check(not g.aerial and g.actor.position.distance_to(pos)<.2 and Vector2(g.yaw,g.pitch)==rot,"FPS position after all views")
    key(KEY_C,true,true)
    key(KEY_C,false,true)
    check(g.aerial and g.study==g.Architecture.EXTERIOR-1 and g.light.raining and g.camera.global_position.is_equal_approx(Vector3(-7.9625,1.58,29.085)),"Shift+C shopfront close-up")
    await press(KEY_V)
    scroll(MOUSE_BUTTON_WHEEL_UP)
    check(is_equal_approx(g.camera.fov,72.),"FPS ignores wheel")
    button(MOUSE_BUTTON_RIGHT,true)
    for i in 6:await get_tree().process_frame
    check(g.camera.fov<71.9,"FPS hold zoom")
    button(MOUSE_BUTTON_RIGHT,false)

func presentation():
    var show=g.cinema
    var start:Vector3=g.actor.position
    var before:Transform3D=g.camera.global_transform
    var s=g.sound
    show.open_title()
    check(show.mode==show.TITLE and show.title.visible and not g.hud.visible,"opening title")
    await press(KEY_DOWN)
    check(show.title.selected==1,"title keyboard navigation")
    await press(KEY_ENTER)
    check(show.mode==show.DEMO and not show.title.visible and not g.hud.visible,"title runs demo")
    var continuous:=true
    var moves:={}
    for index in show.SHOTS.size():
        var spec:Array=show.SHOTS[index]
        moves[spec[1]]=true
        var duration:float=spec[0]
        continuous=continuous and duration>=6. and duration<=8. and show.shot==index
        var eye:Vector3=g.camera.global_position
        var old:Vector3=-g.camera.global_basis.z
        var top:Vector3=g.camera.global_basis.y
        for j in range(1,61):
            show.tick((duration-.01)/60.)
            continuous=continuous and show.shot==index and g.camera.global_transform.is_finite()
            continuous=continuous and old.dot(-g.camera.global_basis.z)>.975 and top.dot(g.camera.global_basis.y)>.975
            old=-g.camera.global_basis.z
            top=g.camera.global_basis.y
        # Compare each shot's actual travel to its full authored path.
        var end:Vector3=g.camera.global_position
        var travel:=end.distance_to(eye)
        if spec[1]==show.ORBIT:
            var center:Vector3=spec[3]
            center.y=eye.y
            travel=absf(rad_to_deg((eye-center).signed_angle_to(end-center,Vector3.UP)))
        elif spec[1]==show.JIB:
            travel=absf(end.y-eye.y)
        check(absf(travel/absf(spec[4])-show.DEMO_MOTION)<.003,"demo motion scale shot %d"%(index+1))
        show.tick(.01001)
    check(continuous and show.shot==0 and moves.size()==4,"all demo moves / durations / camera continuity / loop")
    show.cut(show.FLIGHT,2.)
    s.flyover(.45,g.plane.position,g.camera.global_position,g.pass_time)
    var inbound:float=s.jet.pitch_scale
    var near_gain:float=s.jet_gain
    show.cut(show.FLIGHT,3.91)
    s.flyover(.45,g.plane.position,g.camera.global_position,g.pass_time)
    check(g.plane.visible and s.jet.playing and s.jet_gain>near_gain and s.jet.global_position==g.plane.position,"aircraft audio and closest approach")
    show.cut(show.FLIGHT,5.9)
    s.flyover(.45,g.plane.position,g.camera.global_position,g.pass_time)
    check(inbound>1. and s.jet.pitch_scale<1. and s.jet.stream.loop_mode==AudioStreamWAV.LOOP_FORWARD,"Doppler and looping jet")
    await press(KEY_F10)
    s.flyover(2.,g.plane.position,g.camera.global_position,g.pass_time)
    check(show.mode==show.TITLE and not s.jet.playing,"F10 returns to title, aircraft fades")
    var click:=InputEventMouseButton.new()
    var point:Vector2=show.title.origin()+show.title.button_area(0).get_center()*show.title.unit()
    click.position=get_viewport().get_final_transform()*point
    click.button_index=MOUSE_BUTTON_LEFT
    click.pressed=true
    Input.parse_input_event(click)
    Input.flush_buffered_events()
    click.pressed=false
    Input.parse_input_event(click)
    Input.flush_buffered_events()
    check(show.mode==show.WALK and not g.aerial and g.hud.visible and g.camera.global_transform.is_equal_approx(before),"title mouse start in FPS")
    await press(KEY_F10)
    show.cut(show.FLIGHT,3.6)
    await press(KEY_ESCAPE)
    check(show.mode==show.WALK and not g.aerial and not g.paused and g.actor.position.distance_to(start)<.04 and g.light.raining and not g.light.daylight,"demo restores FPS and weather")
    await press(KEY_C)
    scroll(MOUSE_BUTTON_WHEEL_UP)
    var lens:float=g.camera.fov
    var pose:Transform3D=g.camera.global_transform
    await press(KEY_F10)
    show.cut(1,3.)
    await press(KEY_F10)
    check(g.aerial and g.study==0 and not g.light.raining and g.light.daylight and pose.is_equal_approx(g.camera.global_transform) and is_equal_approx(g.camera.fov,lens),"F10 restores inspection camera and zoom")
    await press(KEY_V)
    await press(KEY_TAB)
    await press(KEY_F10)
    await press(KEY_ESCAPE)
    check(g.paused and g.hud.visible,"demo returns to paused map")
    await press(KEY_TAB)
    await press(KEY_HOME)
    await press(KEY_ENTER)
    check(not g.aerial and show.mode==show.WALK and not g.paused,"return from Home menu")
    check_cloth()

func check_cloth():
    var cuts:={}
    var points:=0
    var corners:=0
    var valid:=true
    for part in g.chunks:
        if part.material_override!=g.light.cloth:continue
        var mesh:Array=part.mesh.surface_get_arrays(0)
        var pos:PackedVector3Array=mesh[Mesh.ARRAY_VERTEX]
        var normal:PackedVector3Array=mesh[Mesh.ARRAY_NORMAL]
        var uv:PackedVector2Array=mesh[Mesh.ARRAY_TEX_UV]
        var params:PackedVector2Array=mesh[Mesh.ARRAY_TEX_UV2]
        var indices:PackedInt32Array=mesh[Mesh.ARRAY_INDEX]
        var n:=pos.size()>>1
        valid=valid and part.extra_cull_margin>.1 and 2*n==pos.size() and indices.size()%12==0
        points+=pos.size()
        corners+=indices.size()
        # Front and back use the same deformation coordinates and opposing normals.
        for j in range(0,n,13):
            cuts[floori(params[j].y/16.)]=true
            valid=valid and uv[j]==uv[j+n] and params[j]==params[j+n]
            valid=valid and normal[j].dot(normal[j+n])<-.999 and absf(pos[j].distance_to(pos[j+n])-.0018)<.00005
    check(valid and cuts.size()==3 and corners>4*points,"indexed fabric, paired wind coordinates and normals on %d vertices"%points)

func check_rtao(active: bool, context: String):
    var registered:=ProjectSettings.has_setting(g.light.RTAO_SETTING)
    var level:float=ProjectSettings.get_setting(g.light.RTAO_SETTING,0.)
    var expected:float=g.light.RTAO_STRENGTH if active else 0.
    check((not g.light.has_rt or registered) and g.light.rtao_enabled==active and is_equal_approx(level,expected),"RTAO "+context)

func check_windows():
    for key in ["probes","shop_probes"]:
        var atlas:Texture2D=g.light.glazing.get_shader_parameter(key)
        check(atlas!=null and atlas.get_size()==Vector2(8192,8192),key+" uses 1024px faces and foreground layers")
    var count:=0
    var valid:=true
    var rooms:={}
    var tenants:={}
    var retail:={21:0,45:0,46:0}
    for part in g.chunks:
        if part.material_override!=g.light.glazing:continue
        var mesh:Array=part.mesh.surface_get_arrays(0)
        var colors:PackedColorArray=mesh[Mesh.ARRAY_COLOR]
        var positions:PackedVector3Array=mesh[Mesh.ARRAY_VERTEX]
        var uv:PackedVector2Array=mesh[Mesh.ARRAY_TEX_UV]
        var params:PackedVector2Array=mesh[Mesh.ARRAY_TEX_UV2]
        for i in range(0,positions.size(),4):
            var span:=positions[i].distance_to(positions[i+1])
            var height:=positions[i].distance_to(positions[i+3])
            valid=valid and absf(colors[i].r*8.-span)<.033 and absf(colors[i].g*4.-height)<.017
            var slot:=(uv[i]*4.).floor()
            valid=valid and slot==(uv[i+2]*4.).floor()
            var material:=roundi(params[i].x)
            var id:=int(slot.x+4.*slot.y)
            if retail.has(material):
                valid=valid and id>=0 and id<8 and params[i].y>0.
                retail[material]+=1
                tenants[id]=true
            else:
                valid=valid and material in [3,32]
                rooms[(id+floori(roundf(colors[i].b*255.)*.25))%8]=true
            count+=1
    check(valid and rooms.size()==8,"room selection and aperture dimensions on %d windows"%count)
    check(tenants.size()==8 and not retail.values().has(0),"shop displays %d, transoms %d, interior glass %d"%[retail[21],retail[45],retail[46]])

func run(game):
    g=game
    g.hud.visible=true
    for j in 42:await get_tree().physics_frame
    await presentation()
    check_windows()
    var sound=g.sound
    check(sound.music.playing and sound.music.stream.loop and sound.music.stream.get_length()>95.9,"score loop")
    check(sound.rain.playing and sound.roof.playing and sound.rain.stream.loop_mode==AudioStreamWAV.LOOP_FORWARD and sound.roof.stream.loop_mode==AudioStreamWAV.LOOP_FORWARD,"two rain loops")
    check(g.light.ambient_occlusion and g.light.env.ssao_enabled==(not g.light.path_traced),"default ambient occlusion")
    check_rtao(g.light.path_traced,"on startup")
    await press(KEY_F6)
    check_rtao(false,"disabled by F6")
    check(not g.light.ambient_occlusion and not g.light.env.ssao_enabled and g.light.surface.get_shader_parameter("contact_ao")==0.,"F6 disables contact shading")
    await press(KEY_F6)
    check_rtao(g.light.path_traced,"restored by F6")
    check(g.light.ambient_occlusion and g.light.surface.get_shader_parameter("contact_ao")==1. and g.light.branches.get_shader_parameter("contact_ao")==1.,"F6 restores contact shading")
    var outside:float=sound.rain.volume_linear
    var under:float=sound.roof.volume_linear
    sound.update_mix(3.,true,true)
    check(sound.rain.volume_linear<outside and sound.roof.volume_linear>under,"shelter crossfade")
    await press(KEY_M)
    sound.update_mix(3.,false,true)
    check(not sound.music_on and sound.music.volume_linear==0. and sound.rain.volume_linear>0.,"M ambience only")
    await press(KEY_M)
    sound.update_mix(3.,false,true)
    check(sound.music_on and sound.music.volume_linear>.1,"M music restored")
    var before:Vector3=g.actor.position
    key(KEY_W)
    for j in 112:await get_tree().physics_frame
    key(KEY_W,false)
    check(g.actor.position.z<before.z-1.7,"W keyboard movement")
    check(sound.foot==2 and sound.shoes.size()==6 and sound.voices[0].pitch_scale<1.,"walking impacts")
    var step_rng:int=sound.rng.state
    sound.step(2.65)
    var walking_gain:float=sound.voices[(sound.foot-1)%sound.voices.size()].volume_linear
    sound.rng.state=step_rng
    sound.step(2.65,true)
    check(is_equal_approx(walking_gain,.8*sound.voices[(sound.foot-1)%sound.voices.size()].volume_linear),"walking gain 80 percent")
    await press(KEY_TAB)
    check(g.paused and g.hud.mouse_filter==Control.MOUSE_FILTER_STOP,"Tab map")
    var e:=InputEventMouseButton.new()
    e.button_index=MOUSE_BUTTON_LEFT
    e.pressed=true
    e.position=g.hud.offset+g.hud.targets[4].get_center()
    g.hud._gui_input(e)
    await get_tree().process_frame
    check(not g.paused and g.actor.position.distance_to(g.ROUTE[4][0])<.19,"map selection")
    await press(KEY_ESCAPE)
    var hud=g.hud
    var last_row:Rect2=hud.targets[g.ROUTE.size()-1]
    var hint_top:float=hud.hint_start-hud.font.get_ascent(21)
    var hint_bottom:float=hud.hint_start+(hud.MAP_HINTS.size()-1)*hud.HINT_STEP+hud.font.get_descent(21)
    var rows:=ceili(g.ROUTE.size()/2.)
    check(hud.targets[rows].position.y==hud.targets[0].position.y and hud.targets[rows].position.x>hud.targets[0].end.x,"two destination columns")
    for i in g.ROUTE.size():
        var cell:Rect2=hud.targets[i]
        var width:float=hud.bold.get_string_size(g.ROUTE[i][2],HORIZONTAL_ALIGNMENT_LEFT,-1,hud.PLACE_SIZE).x
        check(cell.end.y<hint_top and width+44.<cell.size.x,"destination fits %d"%i)
    check(last_row.end.y<hint_top and hud.HINT_STEP>=hud.font.get_height(21) and hint_bottom<hud.targets[g.ROUTE.size()].position.y,"pause menu spacing")
    e.position=hud.offset+last_row.get_center()
    hud._gui_input(e)
    await get_tree().process_frame
    check(not g.paused and g.actor.position.distance_to(g.ROUTE[-1][0])<.24,"pause menu last destination")
    await press(KEY_0)
    check(g.actor.position.distance_to(g.ROUTE[9][0])<.24,"east court")
    await press(KEY_C)
    check(g.study==0 and g.aerial and g.light.daylight,"architecture views")
    await press(KEY_C)
    check(g.study==1,"balcony close-up")
    await press(KEY_V)
    check(g.study<0 and not g.aerial and not g.light.daylight and g.light.raining,"restore walk and weather")
    await press(KEY_MINUS)
    check(g.actor.position.distance_to(g.ROUTE[10][0])<.24,"west court")
    await press(KEY_G)
    check(g.actor.position.distance_to(g.ROUTE[11][0])<.29,"cleared lot")
    await press(KEY_B)
    check(g.study==g.Architecture.EXTERIOR and g.light.afternoon and g.light.daylight,"exterior sequence")
    await press(KEY_B)
    check(g.study==g.Architecture.EXTERIOR+1,"lot view")
    await press(KEY_C)
    check(g.study==0 and not g.light.afternoon,"switch to architecture")
    await press(KEY_P)
    check(not g.aerial and not g.light.daylight and g.light.raining and g.actor.position.distance_to(g.ROUTE[12][0])<.23,"return to park")
    await press(KEY_6)
    check(g.actor.position.distance_to(g.ROUTE[5][0])<.24,"6 apartment")
    await press(KEY_F)
    check(g.torch.visible,"flashlight")
    before=g.actor.position
    await press(KEY_V)
    check(g.aerial and g.camera.global_position.y>40,"aerial camera")
    await press(KEY_V)
    check(not g.aerial and g.actor.position.distance_to(before)<.22 and absf(g.camera.position.y-1.61)<.04,"return to player")
    await all_views()
    await press(KEY_T)
    await press(KEY_R)
    sound.update_mix(3.,false,g.light.raining)
    check(sound.rain.volume_linear==0. and sound.roof.volume_linear==0. and sound.music.volume_linear>.1,"dry mix")
    check(g.light.daylight and not g.fx.showers.visible,"time and rain")
    check(g.light.glazing.get_shader_parameter("daylight")==1. and g.light.glazing.get_shader_parameter("wetness")<.2,"daylight and dry glass")
    await change(KEY_F2)
    check(g.light.balanced,"performance profile")
    await change(KEY_F5)
    check(g.light.ultra and not g.light.balanced and g.get_viewport().scaling_3d_scale>=.999,"ultra resolution")
    if g.light.has_rt:
        check(g.light.env.get("pathtracing_samples_per_pixel")==2 and g.light.env.get("pathtracing_max_bounces")==3,"ultra PT budget")
    await change(KEY_F5)
    check(not g.light.ultra and not g.light.balanced,"high quality")
    if g.light.has_rt:
        await change(KEY_F3)
        check_rtao(false,"disabled in Forward+")
        check(not g.light.path_traced and g.light.dlss,"DLSS Super Resolution")
        check(g.light.env.ssao_enabled and g.light.surface.get_shader_parameter("traced_contact")==0.,"raster AO after F3")
        await change(KEY_F3)
        check_rtao(true,"restored after F3")
        check(g.light.path_traced and g.light.dlss,"DLSS Ray Reconstruction")
        check(not g.light.env.ssao_enabled and g.light.surface.get_shader_parameter("traced_contact")>0.,"path traced contact shading after F3")
    # Exercise a burst inside one warmup interval. The last request wins.
    if g.light.has_rt:
        await press(KEY_F2)
        await press(KEY_F5)
        await press(KEY_F5)
        await press(KEY_F3)
        await press(KEY_F3)
        for i in 34:await RenderingServer.frame_post_draw
        check(not g.profile_queued and not g.light.ultra and not g.light.balanced and g.light.path_traced,"rapid profile sequence")
    await press(KEY_ESCAPE)
    check(g.paused,"pause")
    await press(KEY_ESCAPE)
    check(not g.paused,"resume")
    print("CONTROLS ",failures," failed")
    await g.close_game(1 if failures else 0)
