extends Node
# A recorded walk using the same CharacterBody and walk_step as the keyboard.
var game
var frame_id:=0
var frame_directory:=""
var output_id:=-24
var stepped_for:=-1
var landscape:=false
var soundscape:=false
var demo:=false
var windows:=false
var shops:=false
var laundry:=false
var demo_frames:=0

func save_frame():
    if output_id<0:
        output_id+=1
        return
    var file:=frame_directory+"/%04d.jpg"%output_id
    var result:=get_viewport().get_texture().get_image().save_jpg(file,.966)
    if result!=OK:
        push_error("Could not write "+file)
        get_tree().quit(1)
    output_id+=1

func orient(target:Vector3):
    var dir:Vector3=(target-game.camera.global_position).normalized()
    game.yaw=atan2(-dir.x,-dir.z)
    game.pitch=asin(dir.y)
    game.aim()

func start(g):
    game=g
    game.hud.visible=false
    game.fly_past(-8.)
    var args:=OS.get_cmdline_user_args()
    landscape=args.has("--landscape")
    soundscape=args.has("--soundscape")
    demo=args.has("--demo")
    laundry=args.has("--laundry")
    shops=args.has("--shops")
    windows=args.has("--windows")
    if demo:
        demo_frames=4*30
        for shot in game.cinema.SHOTS:demo_frames+=roundi(shot[0]*30.)
        print("DEMO frames ",demo_frames)
        game.cinema.open_title()
    elif laundry or shops:
        game.toggle_aerial()
        tracking_pass(0.,LAUNDRY_SHOTS if laundry else MARKET_SHOTS)
    elif windows:
        game.toggle_aerial()
        windows_pass(0.)
    elif soundscape:
        game.place(Vector3(.24,.085,24.4),Vector3(-.6,2.55,14.26))
    elif landscape:
        game.light.afternoon=true
        compose(game.Architecture.EXTERIOR,Vector3(-8,0,-14))
    else:compose(0,Vector3(-6,0,6))
    if args.has("--frames"):
        frame_directory=args[args.find("--frames")+1]
        DirAccess.make_dir_recursive_absolute(frame_directory)
        RenderingServer.frame_post_draw.connect(save_frame)
    print("REEL start")

func _physics_process(dt):
    if not game:return
    # Streamline uses a real presentation clock. Advance exactly four 120 Hz
    # movement steps per saved image when driving an offline 30 fps sequence.
    if not frame_directory.is_empty():
        if output_id<0 or stepped_for==output_id:return
        stepped_for=output_id
        for i in 4:
            step(1./120.)
            if not demo and frame_id>2784:return
    else:
        step(dt)

func weather(day:bool):
    if game.light.daylight==day and game.light.raining!=day:return
    game.light.daylight=day
    game.light.raining=not day
    game.light.weather()

func compose(index:int,offset:Vector3,slide:Vector3=Vector3.ZERO):
    var view:Array=game.Architecture.VIEWS[index]
    if not game.aerial:game.toggle_aerial()
    weather(view[3])
    game.camera.global_position=view[0]+offset
    game.camera.look_at(view[1]+slide)
    game.camera.fov=view[2]
    game.detail()

func outside(t:float,dt:float):
    var start:int=game.Architecture.EXTERIOR
    if t<4.76:
        compose(start,Vector3(4,0,7)*(t-2.))
    elif t<8.8:
        compose(start+1,Vector3(.85,.016,.72)*(t-6.78))
    elif t<11.6:
        compose(start+5,Vector3(2.9,-.21,0)*(t-10.2))
    elif t<14.6:
        compose(start+3,Vector3(3.72,-.85,1.55)*(t-13.))
    elif t<18.4:
        if game.aerial:
            game.toggle_aerial()
            game.place(Vector3(13,.085,74),Vector3(-10,12,25))
            game.camera.fov=57.
        game.move_feet(Vector3(-.317,0,-.934),8,dt)
        orient(Vector3(-14.8+10.*smoothstep(14.6,18.4,t),12.6,25.))
    elif t<21.28:
        compose(start+2,Vector3(.89,0,.82)*(t-19.6))
    else:
        compose(start+7,Vector3(-2,3.,2.12)*(t-22.18))
    if t>=23.2:
        print("REEL complete")
        get_tree().quit()

func rainy_walk(t:float,dt:float):
    if t<8.25:
        # Progress along the actual south market floor and look up at the laundry.
        game.move_feet(Vector3.FORWARD,8 if t<2.2 else 0,dt)
        var up:=smoothstep(4.5,8.25,t)
        orient(game.camera.global_position+Vector3(-.66+up*1.3,.46+4.21*up,-8.7))
    elif t<11.55:
        compose(2,Vector3(.43,.16,0)*(t-9.86))
    elif t<14.65:
        compose(3,Vector3.ZERO)
        game.fly_past(t-13.1)
    elif t<18.25:
        game.fly_past(-8.)
        compose(4,Vector3(.48,0,0)*(t-16.24))
    else:
        if game.study<0:
            # Advance through the three exterior presets to the evening lot.
            for i in 3: game.architecture_view(false,true)
            game.inspection.dragging=MOUSE_BUTTON_RIGHT
        game.inspection.motion(game.camera,Vector2(.021*dt*game.get_window().size.y,0),false)
        game.camera.fov=45.5-8.*smoothstep(18.25,23.2,t)
        game.detail()
    if t>=23.2:
        print("REEL complete")
        get_tree().quit()

# Cut time, start and end of the camera move, focus, vertical FOV and daylight.
# The market route leads from the pharmacy to the alley, bridge and dining room.
const MARKET_SHOTS := [
    [5., Vector3(-9.32,1.62,32.65), Vector3(-8.24,1.69,31.66), Vector3(-7.96,1.67,26.25), 43., false],
    [11.2, Vector3(.2,1.57,24.6), Vector3(.06,1.62,21.28), Vector3(0,1.94,14), 60., false],
    [17.2, Vector3(4.8,8.55,3.12), Vector3(1.62,8.58,3.12), Vector3(-6.5,8.62,3.12), 62., false],
    [23.2, Vector3(-11.67,8.57,3.5), Vector3(-11.62,8.51,2.12), Vector3(-11.5,8.4,-1.24), 65., false],
]
# High wide establishing shot, low oblique, cloth detail, rainy side view.
const LAUNDRY_SHOTS := [
    [6.2, Vector3(16.7,17.8,33.5), Vector3(18.48,17.14,32.41), Vector3(21.39,15.35,27.55), 32., true],
    [11.9, Vector3(14.9,13.8,29.96), Vector3(13.84,14.14,30.38), Vector3(11.94,15.,27.66), 30., true],
    [17.7, Vector3(-34.14,14.12,29.82), Vector3(-33.22,13.91,29.69), Vector3(-33.45,13.99,27.85), 34., true],
    [23.2, Vector3(-44.5,19.3,30.8), Vector3(-42.82,18.07,30.39), Vector3(-40.66,16.37,26.86), 31., false],
]

func tracking_pass(t:float,shots:Array):
    var start:=0.
    for shot in shots:
        if t<shot[0] or shot==shots.back():
            var u:=smoothstep(start,shot[0],t)
            var eye:Vector3=shot[1]
            weather(shot[5])
            game.camera.global_position=eye.lerp(shot[2],u)
            game.camera.look_at(shot[3])
            game.camera.fov=shot[4]
            game.detail()
            break
        start=shot[0]
    if t>=shots.back()[0]:
        print("REEL complete")
        get_tree().quit()

# The gaze stays on a fixed opening as the camera crosses the facade.
func windows_pass(t:float):
    var pane:Vector3
    var travel:Vector3
    var lens:float
    if t<5.:
        pane=Vector3(39.94,15.14,-8.32)
        travel=Vector3(-2.1+.67*t,-1.13+.35*t,11.2)
        lens=39.
    elif t<11.6:
        var u:=smoothstep(5.,11.6,t)
        pane=Vector3(-11.16,19.46,-26.81)
        travel=Vector3(lerpf(-2.11,2.11,u),lerpf(-.21,.19,u),-5.16)
        lens=29.
    elif t<17.9:
        var u:=smoothstep(11.6,17.9,t)
        pane=Vector3(40.,14.09,-8.32)
        travel=Vector3(lerpf(2.24,-2.24,u),lerpf(.42,-.06,u),5.24)
        lens=30.
    else:
        var u:=smoothstep(17.9,23.2,t)
        pane=Vector3(25.2,29.74,26.39)
        travel=Vector3(-1.69+3.09*u,.33-1.48*u,5.53+5.54*u)
        lens=32.
    game.camera.global_position=pane+travel
    game.camera.look_at(pane)
    game.camera.fov=lens
    game.detail()
    if t>=23.2:
        print("REEL complete")
        get_tree().quit()

func step(dt):
    var t:=float(frame_id)/120.
    frame_id+=1
    if demo:
        if frame_id==481:game.cinema.toggle_demo()
        else:game.cinema.tick(dt)
        if frame_id==demo_frames*4:
            print("REEL complete")
            get_tree().quit()
        return
    if laundry or shops:
        tracking_pass(t,LAUNDRY_SHOTS if laundry else MARKET_SHOTS)
        return
    if windows:
        windows_pass(t)
        return
    if soundscape:
        rainy_walk(t,dt)
        return
    if landscape:
        outside(t,dt)
        return
    if t<4.:
        compose(0,Vector3(1,0,-1)*(t*3.-6.))
    elif t<7.:
        var slide:=Vector3((t-5.5)*1.6,.33*(t-5.5),0)
        compose(1,slide,slide*.85)
    elif t<11.:
        if game.aerial:
            game.toggle_aerial()
            weather(false)
            game.place(Vector3(38.37,.08,5.96),Vector3(39.04,5.8,-2.))
        game.move_feet(Vector3.FORWARD,8,dt)
        var up:=smoothstep(7.48,11.,t)
        orient(game.camera.global_position+Vector3(.67-up*.6,4.12+9.*up,-8.+2.4*up))
    elif t<14.:
        compose(3,Vector3.ZERO)
        game.fly_past(t-12.5)
    elif t<17.:
        game.fly_past(-8.)
        compose(4,Vector3((t-15.5)*.52,0.,0.))
    elif t<20.2:
        compose(8,Vector3(-1.,0.,1.)*(t-18.6)*3.2)
    else:
        game.orbit=.73-(t-20.2)*.087
        game.altitude=83.+(t-20.2)*4.
        game.update_orbit()
        if t>=23.2:
            print("REEL complete")
            get_tree().quit()
