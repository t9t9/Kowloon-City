extends Node3D
const Lighting=preload("res://lighting.gd")
const Architecture = preload("res://architecture.gd")
const ROUTE = [
    [Vector3(.26,.075,23.45),Vector3(-.32,2.35,14.26),"남문 시장"],
    [Vector3(-.76,.075,24.86),Vector3(-3.9,1.55,23.04),"국수 가게"],
    [Vector3(-2.55,.075,.13),Vector3(5.7,8.3,2.26),"빨래 중정"],
    [Vector3(7.13,.095,3.96),Vector3(7.10,2.39,-.51),"동쪽 계단"],
    [Vector3(5.04,7.065,3.12),Vector3(-6.5,8.56,3.12),"3층 공중 복도"],
    [Vector3(-11.63,7.062,3.33),Vector3(-11.29,8.44,-1.24),"서쪽 주택"],
    [Vector3(10.31,31.57,6.56),Vector3(3.84,33.38,17.55),"옥상 급수탑"],
    [Vector3(-7.4,.072,36.48),Vector3(4,6.31,25.9),"외곽 도로"],
    [Vector3(-14.31,.072,11.52),Vector3(-14.52,1.62,-1.5),"서쪽 골목"],
    [Vector3(37.87,.08,5.76),Vector3(39.9,9.86,-7.9),"동쪽 우물 중정"],
    [Vector3(-38.57,.08,-4.96),Vector3(-37.8,8.3,7.41),"서쪽 우물 중정"],
    [Vector3(-93,.111,62.6),Vector3(-42,16.82,17),"서남쪽 공터"],
    [Vector3(13,.08,74),Vector3(-10,13,26),"남쪽 공원"]
]
var opts := OS.get_cmdline_user_args()
var plane:=Node3D.new()
var approach:=-8.0
var pass_time:=-8.0
var headless := DisplayServer.get_name()=="headless"
var automation := opts.has("--capture") or opts.has("--verify") or opts.has("--reel") or opts.has("--controls")
var native := WalledCity.new()
var light := Lighting.new()
var actor := CharacterBody3D.new()
var camera := Camera3D.new()
var torch := SpotLight3D.new()
var chunks: Array[MeshInstance3D]=[]
const Soundscape = preload("res://soundscape.gd")
var sound: Soundscape
var stride:=0.
var sway:=0.
var pitch:=0.
var yaw:=0.
var jump:=false
var paused:=false
var closing:=false
var last_eye:=Vector3.INF
var hud
var cinema
var fx
var aerial:=false
var orbit:=-.826
var distance:=139.0
var altitude:=98.0
var study:=-1
var inspection:=preload("res://inspection.gd").new()
const MOUSE_HELP="휠 확대·축소    왼쪽 드래그 이동    오른쪽 드래그 회전    V 복귀"
var prior_weather:=Vector2i.ZERO
var startup_ms:=Time.get_ticks_msec()

func _ready():
    get_window().title="구룡성채"
    var t:=Time.get_ticks_msec()
    var ground:=Node3D.new()
    ground.name="Buildings"
    add_child(ground)
    var city:Dictionary=native.construct(ground)
    if city.has("terrain") and not city.terrain.is_empty():
        var body:=StaticBody3D.new()
        body.name="Landscape"
        var terrain:=ConcavePolygonShape3D.new()
        terrain.set_faces(city.terrain)
        var terrain_shape:=CollisionShape3D.new()
        terrain_shape.shape=terrain
        body.add_child(terrain_shape)
        ground.add_child(body)
        city.colliders+=1
    print("KOWLOON ",city.triangles," triangles / ",city.sections.size()," mesh batches / ",city.colliders," colliders / ",city.lights.size()," lights / build ",Time.get_ticks_msec()-t," ms")
    add_child(light)
    light.setup(city,headless)
    add_child(plane)
    if not headless:
        for body in city.get("airframe",[]):
            var section:=MeshInstance3D.new()
            section.mesh=body
            section.material_override=light.surface
            plane.add_child(section)
        fly_past(approach)
        for mesh in city.sections:
            var part:=MeshInstance3D.new()
            part.mesh=mesh
            if chunks.size()>=city.spray_start:
                part.material_override=light.branches
            elif chunks.size()>=city.cloth_start:
                part.material_override=light.cloth
                part.extra_cull_margin=.13
            elif chunks.size()>=city.window_start:
                part.material_override=light.glazing
            else:
                part.material_override=light.surface
            add_child(part)
            chunks.append(part)
    var residents:=preload("res://street_life.gd").new()
    add_child(residents)
    residents.setup(city.terrain,city.paving)
    var capsule:=CapsuleShape3D.new()
    capsule.height=1.78
    capsule.radius=.279
    var shape:=CollisionShape3D.new()
    shape.position.y=.897
    shape.shape=capsule
    actor.add_child(shape)
    actor.floor_snap_length=.37
    actor.floor_max_angle=deg_to_rad(46)
    actor.floor_constant_speed=true
    actor.floor_stop_on_slope=true
    actor.max_slides=6
    actor.safe_margin=.004
    add_child(actor)
    actor.add_child(camera)
    camera.position.y=1.608
    camera.near=.045
    camera.far=586
    camera.fov=72
    camera.current=true
    torch.visible=false
    torch.spot_angle=28
    torch.spot_range=15
    torch.spot_attenuation=2.6
    torch.light_energy=5.71
    torch.light_color=Color("ffedc5")
    torch.shadow_enabled=true
    torch.position=Vector3(.118,-.156,0)
    camera.add_child(torch)
    go(0)
    if headless:
        light.sun.free()
    else:
        sound=Soundscape.new()
        add_child(sound)
        fx=preload("res://weather.gd").new()
        add_child(fx)
        fx.setup(self,city.steam)
        hud=preload("res://guide.gd").new()
        add_child(hud)
        hud.setup(self)
        hud.visible=not automation
        cinema=preload("res://cinema.gd").new()
        cinema.setup(self)
        if not automation:
            get_tree().auto_accept_quit=false
            cinema.open_title()
    print("CITY READY ",Time.get_ticks_msec()-startup_ms," ms")
    if opts.has("--capture"): call_deferred("capture")
    if opts.has("--verify"): call_deferred("verify")
    if opts.has("--reel"):
        var reel=load("res://reel.gd").new()
        add_child(reel)
        reel.start(self)
    if opts.has("--controls"): call_deferred("controls")

func go(index:int):
    if aerial:toggle_aerial()
    var shot:Array=ROUTE[index]
    place(shot[0],shot[1])
    if hud and (not automation or opts.has("--controls")):
        pause_game(false)
        hud.note(shot[2])

func place(pos:Vector3,target:Vector3):
    actor.position=pos
    actor.velocity=Vector3.ZERO
    actor.reset_physics_interpolation()
    camera.position=Vector3(0,1.608,0)
    var dir:Vector3=(target-camera.global_position).normalized()
    yaw=atan2(-dir.x,-dir.z)
    pitch=asin(dir.y)
    jump=false
    aim()
    detail(true)

func architecture_view(backwards:=false,exterior:=false):
    var begin:int=Architecture.EXTERIOR if exterior else 0
    var length:int=Architecture.VIEWS.size()-begin if exterior else Architecture.EXTERIOR
    if study<0:
        prior_weather=Vector2i(int(light.daylight),int(light.raining))
        if not aerial:toggle_aerial()
    if study<begin or study>=begin+length:
        study=begin+length-1 if backwards else begin
    else:
        study=begin+posmod(study-begin+(-1 if backwards else 1),length)
    light.afternoon=exterior
    if study==3:approach=-2.3
    var view:Array=Architecture.VIEWS[study]
    camera.global_position=view[0]
    camera.look_at(view[1])
    camera.fov=view[2]
    inspection.reset(view[1])
    sync_pointer()
    light.daylight=view[3]
    light.raining=not view[3]
    light.weather()
    detail(true)
    var key:="B" if exterior else "C"
    hud.note("%02d/%02d   %s     %s 다음    Shift+%s 이전    "%[study-begin+1,length,view[4],key,key]+MOUSE_HELP)

func toggle_aerial():
    if study>=0:
        study=-1
        light.afternoon=false
        light.daylight=bool(prior_weather.x)
        light.raining=bool(prior_weather.y)
        light.weather()
    aerial=not aerial
    sync_pointer()
    jump=false
    if aerial:
        camera.top_level=true
        torch.visible=false
        update_orbit()
        hud.note("항공 시점    ·    W S 거리    A D 회전    Q E 높이    "+MOUSE_HELP)
    else:
        camera.top_level=false
        camera.position=Vector3(0,1.608,0)
        camera.fov=72.
        aim()
        hud.note("1인칭 시점")
    detail(true)

func update_orbit():
    camera.fov=47.5
    var x:=sin(orbit)*distance
    var z:=cos(orbit)*distance
    inspection.reset(Vector3(0,16.5,0))
    var clearance:=inspection.floor_height(Vector3(x,0,z),true)
    camera.global_position=Vector3(x,maxf(altitude,clearance),z)
    camera.look_at(inspection.pivot)
    detail()

func aim():
    camera.rotation=Vector3(pitch,yaw,0)
func detail(force:=false):
    if headless:return
    var eye:=camera.global_position
    if not force and last_eye.distance_squared_to(eye)<1.0:return
    last_eye=eye
    var reach:=.73 if light.balanced else (1.43 if light.ultra else 1.06)
    if aerial:
        # Narrow lenses resolve smaller details at the same eye position.
        # Bound the extra geometry for long shots over the whole district.
        var lens_scale:=clampf(tan(deg_to_rad(12.5))/tan(deg_to_rad(camera.fov)*.5),1.,3.)
        reach*=3.55*lens_scale
    for id in native.update_detail(eye,reach):
        chunks[absi(id)-1].visible=id>0

func sync_pointer():
    inspection.dragging=MOUSE_BUTTON_NONE
    if not automation:
        Input.mouse_mode=Input.MOUSE_MODE_VISIBLE if paused or aerial else Input.MOUSE_MODE_CAPTURED

func pause_game(open:bool):
    paused=open
    jump=false
    sync_pointer()
    hud.menu(open)

func close_game(code:=0):
    if closing:return
    closing=true
    paused=true
    Input.mouse_mode=Input.MOUSE_MODE_VISIBLE
    if sound: sound.shutdown()
    if light.can_dlss:
        # Stop submitting scene work while the final present and audio drain.
        camera.clear_current(false)
        hud.hide()
        # Minimized windows may stop presenting entirely.
        var target:=Engine.get_frames_drawn()+6
        var deadline:=Time.get_ticks_msec()+300
        while Engine.get_frames_drawn()<target and Time.get_ticks_msec()<deadline:
            await get_tree().process_frame
        if Engine.get_frames_drawn()>=target:
            get_viewport().get_texture().get_image()
    # The sound server retires detached playback handles on the next mix cycle.
    var when:=Time.get_ticks_msec()+160
    while Time.get_ticks_msec()<when:
        await get_tree().process_frame
    print("Shutdown ",code)
    get_tree().quit(code)

func _notification(what):
    if what==NOTIFICATION_WM_CLOSE_REQUEST and not automation:
        close_game()
    if what==NOTIFICATION_APPLICATION_FOCUS_OUT and not automation and hud and cinema and cinema.mode==cinema.WALK:
        pause_game(true)

func _input(event):
    if closing or (automation and not opts.has("--controls")) or not hud:return
    if cinema.handle(event):return
    if not paused and aerial:
        if event is InputEventMouseButton:
            var was_dragging:=inspection.dragging
            var previous_fov:=camera.fov
            inspection.button(camera,event)
            if previous_fov!=camera.fov:detail(true)
            if was_dragging!=inspection.dragging and not automation:
                if inspection.dragging==MOUSE_BUTTON_NONE:
                    Input.mouse_mode=Input.MOUSE_MODE_VISIBLE
                    get_viewport().warp_mouse(inspection.cursor)
                else:
                    Input.mouse_mode=Input.MOUSE_MODE_CAPTURED
            return
        if event is InputEventMouseMotion:
            inspection.motion(camera,event.screen_relative,study<0)
            detail()
            return
    if event is InputEventMouseMotion and not paused and Input.mouse_mode==Input.MOUSE_MODE_CAPTURED:
        var sensitivity:=.00172*(camera.fov/72.)
        yaw=wrapf(yaw-event.screen_relative.x*sensitivity,-PI,PI)
        pitch=clampf(pitch-event.screen_relative.y*sensitivity,-1.53,1.53)
        aim()
    if not (event is InputEventKey and event.pressed and not event.echo):return
    var code:int=event.physical_keycode
    if paused and code in [KEY_V,KEY_C,KEY_B]:pause_game(false)
    if code>=KEY_1 and code<=KEY_9:
        go(code-KEY_1)
        return
    match code:
        KEY_ESCAPE,KEY_TAB:pause_game(not paused)
        KEY_F11:
            var w:=get_window()
            w.mode=Window.MODE_WINDOWED if w.mode==Window.MODE_FULLSCREEN else Window.MODE_FULLSCREEN
        KEY_0:go(9)
        KEY_MINUS:go(10)
        KEY_C:architecture_view(event.shift_pressed)
        KEY_B:architecture_view(event.shift_pressed,true)
        KEY_G:go(11)
        KEY_P:go(12)
        KEY_V:toggle_aerial()
        KEY_SPACE:jump=not paused and not aerial
        KEY_F:
            if study>=0:return
            torch.visible=not torch.visible
            hud.note("손전등 켜짐" if torch.visible else "손전등 꺼짐")
        KEY_M:
            sound.music_on=not sound.music_on
            hud.note("배경 음악   ·   九龍夜雨  구룡야우" if sound.music_on else "배경 음악 꺼짐")
        KEY_T:
            light.daylight=not light.daylight
            light.weather()
            hud.note("한낮" if light.daylight else "해 질 녘")
        KEY_R:
            light.raining=not light.raining
            light.weather()
            hud.note("비" if light.raining else "비 그침")
        KEY_H:hud.minimal=not hud.minimal
        KEY_F2,KEY_F3,KEY_F5:
            request_profile(code)
        KEY_F6:
            light.ambient_occlusion=not light.ambient_occlusion
            light.apply_ao()
            var mode:="RTAO" if light.rtao_enabled else "AO"
            hud.note("주변광 차폐  ·  "+mode+" 켜짐" if light.ambient_occlusion else "주변광 차폐  ·  AO 꺼짐")
        KEY_F4:hud.stats=not hud.stats
        KEY_F12:save_view()
    hud.queue_redraw()

# Coalesce rapid key presses. A fresh Streamline context needs four warmup
# draws, then a period of normal rendering before another history reset.
var pending_profile:=Vector3i.ZERO
var profile_queued:=false
var last_change:=0
const PROFILE_FRAMES=20

func request_profile(code:int):
    if not profile_queued:
        pending_profile=Vector3i(int(light.balanced),int(light.ultra),int(light.path_traced))
    match code:
        KEY_F2:
            pending_profile.x=1-pending_profile.x
            pending_profile.y=0
        KEY_F5:
            pending_profile.y=1-pending_profile.y
            pending_profile.x=0
        KEY_F3:
            if not light.has_rt:
                hud.note("패스 트레이싱은 RTX 실행본과 호환 GPU에서 지원합니다")
                return
            pending_profile.z=1-pending_profile.z
    profile_queued=true

func apply_pending_profile():
    if not profile_queued:return
    if light.can_dlss and Engine.get_frames_drawn()-last_change<PROFILE_FRAMES:return
    profile_queued=false
    if pending_profile==Vector3i(int(light.balanced),int(light.ultra),int(light.path_traced)):return
    light.balanced=bool(pending_profile.x)
    light.ultra=bool(pending_profile.y)
    light.path_traced=bool(pending_profile.z)
    light.quality()
    last_change=Engine.get_frames_drawn()
    detail(true)
    hud.note(light.settings_text())
    hud.queue_redraw()

func _physics_process(dt):
    if (automation and not opts.has("--controls")) or paused or (cinema and cinema.mode!=cinema.WALK):return
    var d:=Vector3(float(Input.is_physical_key_pressed(KEY_D))-float(Input.is_physical_key_pressed(KEY_A)),0,
        float(Input.is_physical_key_pressed(KEY_S))-float(Input.is_physical_key_pressed(KEY_W)))
    if study>=0:return
    if aerial:
        d.y=float(Input.is_physical_key_pressed(KEY_E))-float(Input.is_physical_key_pressed(KEY_Q))
        inspection.fly(camera,d,dt)
        detail()
        return
    var flag:=2 if jump else 0
    jump=false
    if Input.is_physical_key_pressed(KEY_SHIFT):flag|=4
    if Input.is_physical_key_pressed(KEY_CTRL):flag|=8
    move_feet(d.rotated(Vector3.UP,yaw),flag,dt)

func move_feet(direction:Vector3,flag:int,dt:float):
    var vel:Vector3=native.walk(actor,direction,flag,dt)
    if actor.position.y < -5:go(0)
    var pace:=Vector2(vel.x,vel.z).length() if actor.is_on_floor() else 0.
    # Keep the footfall and camera bob in phase as step length changes.
    var step_length:=.78+.20*smoothstep(1.3,2.65,pace)+.47*smoothstep(2.65,5.25,pace)
    stride+=pace*dt/step_length
    sway=lerpf(sway,minf(1.,pace*.41),1.-exp(-13*dt))
    if stride>=1.:
        stride-=1.
        if sound: sound.step(pace,(flag & 4)!=0 and (flag & 8)==0)
    camera.position.y=1.608+sway*.016*sin(stride*TAU)
    detail()

func fly_past(time:float):
    pass_time=time
    var d:=time*64.
    plane.position=Vector3(38.4+d,167.-d*.052,-d*.325)
    plane.rotation=Vector3(0,.314,-.033)
    plane.visible=absf(d)<399.

func _process(dt):
    if headless or closing:return
    if cinema.mode!=cinema.WALK:
        if not automation:cinema.tick(dt)
    elif not paused and not opts.has("--capture") and not opts.has("--reel"):
        approach=wrapf(approach+dt,-33.,8.)
        fly_past(approach)
    apply_pending_profile()
    sound.update_mix(dt,sheltered(camera.global_position),light.raining)
    sound.flyover(dt,plane.global_position,camera.global_position,pass_time)
    if not aerial and (not automation or opts.has("--controls")):
        var zoom:=Input.is_mouse_button_pressed(MOUSE_BUTTON_RIGHT) and not paused
        camera.fov=lerpf(camera.fov,36.72 if zoom else 72.,1.-exp(-dt*11))

func sheltered(p:Vector3)->bool:
    if p.y>31.5:return false
    if absf(p.z)<1.96 and p.y<3.61:
        var x:=absf(p.x)
        if (x>28.84 and x<31.16) or (x>45.65 and x<54.11):return true
    return (abs(p.x)> (2.82 if p.z>0 else 2.15) and abs(p.x)<16.0 and abs(p.z)>6 and abs(p.z)<26) or (abs(p.z)<6 and abs(p.x)>5.83 and abs(p.x)<15.98) or (abs(p.z-3.12)<1.15 and p.y<20.3)

func save_view():
    var dir:=OS.get_user_data_dir()+"/Photos/"
    DirAccess.make_dir_recursive_absolute(dir)
    var show_hud:bool=hud.visible
    hud.visible=false
    await RenderingServer.frame_post_draw
    var path:=dir+Time.get_datetime_string_from_system().replace(":","-")+".png"
    var ok:=get_viewport().get_texture().get_image().save_png(path)==OK
    hud.visible=show_hud and cinema.mode==cinema.WALK
    hud.note("사진 저장　"+path if ok else "사진 저장 실패")

func capture():
    var qa=load("res://tour.gd").new()
    add_child(qa)
    await qa.capture(self)

func controls():
    var tests=load("res://controls_test.gd").new()
    add_child(tests)
    await tests.run(self)

func verify():
    var qa=load("res://checks.gd").new()
    add_child(qa)
    await qa.run(self)

