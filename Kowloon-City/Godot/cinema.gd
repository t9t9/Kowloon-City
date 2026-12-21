extends RefCounted

enum { WALK, TITLE, DEMO }
enum { DOLLY, TRUCK, JIB, ORBIT }
# Duration, move, eye, focus, travel in metres (degrees for orbit), FOV, sky
# (rain / clear / afternoon), focus drift. Camera paths stay in open space.
const SHOTS=[
    [7.2,ORBIT, Vector3(-9.2,2.2,37.6),Vector3(2.3,7.2,25.1),30.,62.,0,Vector3(0,1.65,0)],
    [7.6,DOLLY, Vector3(.16,1.64,24.55),Vector3(-.22,2.65,13.0),5.65,61.,0,Vector3(.74,2.05,0)],
    [6.8,TRUCK, Vector3(9.82,17.64,35.85),Vector3(8.6,17.48,26.8),5.4,31.,1,Vector3(5.15,.38,0)],
    [7.8,JIB, Vector3(38.38,1.76,.76),Vector3(38.35,36,-3.95),4.2,69.,1,Vector3(.04,0,6.8)],
    [7.1,ORBIT, Vector3(82,23,59),Vector3(22,16.8,10),-36.,47.,2,Vector3(-7,2,1)],
    [6.7,DOLLY, Vector3(4.75,8.61,3.12),Vector3(-6.5,8.68,3.12),5.5,66.,0,Vector3(0,.18,.22)],
    [6.5,TRUCK, Vector3(-12.07,8.57,3.33),Vector3(-11.65,8.36,-1.24),1.03,70.,0,Vector3(.51,.17,0)],
    [7.5,JIB, Vector3(-2.46,1.79,.04),Vector3(5.7,7.55,2.26),2.19,66.,0,Vector3(-.74,3.6,0)],
    [7.0,TRUCK, Vector3(9.66,33.11,8.54),Vector3(6.8,32.67,15.4),1.75,61.,1,Vector3(-.83,.48,0)],
    [8.0,ORBIT, Vector3(-129,105,90),Vector3(-1,8,3),-25.,46.,2,Vector3(2,6,0)],
    [7.0,DOLLY, Vector3(13,2.1,74),Vector3(-10,13,26),10.4,56.,2,Vector3(4,1,0)],
    [7.6,JIB, Vector3(37.94,3.2,5.28),Vector3(39.7,10.3,-7.9),11.,60.,0,Vector3(-1.5,9.8,0)],
    [6.6,TRUCK, Vector3(-.86,1.61,25.38),Vector3(-3.94,1.61,23.64),1.18,60.,0,Vector3(0,.18,-.65)],
]
const FLIGHT=3
const DEMO_MOTION := 0.70
var game
var mode:=WALK
var shot:=0
var clock:=0.
var return_to_title:=false
var previous:Dictionary
var title:=preload("res://title.gd").new()
var shade:=ColorRect.new()
var curtain:=ColorRect.new()

func setup(g):
    game=g
    for node in [shade,title,curtain]:
        g.add_child(node)
        node.mouse_filter=Control.MOUSE_FILTER_IGNORE
        node.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
        node.hide()
    title.setup(g)
    var grade:=ShaderMaterial.new()
    grade.shader=preload("res://titleshade.gdshader")
    shade.material=grade
    curtain.color=Color.BLACK

func save_view():
    var cam:Camera3D=game.camera
    previous={
        "top":cam.top_level,"pose":cam.transform,"lens":cam.fov,
        "aerial":game.aerial,"paused":game.paused,"hud":game.hud.visible,
        "torch":game.torch.visible,"plane":game.pass_time,
        "day":game.light.daylight,"rain":game.light.raining,"warm":game.light.afternoon,
    }
    game.inspection.dragging=MOUSE_BUTTON_NONE
    game.jump=false
    game.aerial=true
    game.paused=false
    cam.top_level=true
    game.torch.visible=false
    game.hud.hide()

func resume():
    var cam:Camera3D=game.camera
    mode=WALK
    title.hide()
    shade.hide()
    curtain.hide()
    game.aerial=previous.aerial
    cam.top_level=previous.top
    cam.transform=previous.pose
    cam.fov=previous.lens
    game.hud.visible=previous.hud
    game.torch.visible=previous.torch
    game.fly_past(previous.plane)
    game.light.daylight=previous.day
    game.light.raining=previous.rain
    game.light.afternoon=previous.warm
    game.light.weather()
    game.pause_game(previous.paused)
    game.detail(true)
    if not game.automation:Input.set_default_cursor_shape(Input.CURSOR_ARROW)

func weather(style:int):
    game.light.afternoon=style==2
    game.light.daylight=style!=0
    game.light.raining=style==0
    game.light.weather()

func open_title(resume_game:=false):
    if mode==WALK:save_view()
    mode=TITLE
    clock=0.
    curtain.hide()
    shade.show()
    title.enter(resume_game)
    weather(0)
    game.fly_past(-8.)
    frame(0.)
    game.detail(true)
    if not game.automation:
        Input.mouse_mode=Input.MOUSE_MODE_VISIBLE
        Input.set_default_cursor_shape(Input.CURSOR_ARROW)

func toggle_demo():
    if mode==DEMO:
        if return_to_title:open_title(title.returning)
        else:resume()
        return
    return_to_title=mode==TITLE
    if mode==WALK:save_view()
    mode=DEMO
    shade.hide()
    title.hide()
    curtain.show()
    if not game.automation:Input.mouse_mode=Input.MOUSE_MODE_HIDDEN
    cut(0,0.)

func cut(index:int,at:float):
    shot=posmod(index,SHOTS.size())
    clock=at
    weather(SHOTS[shot][6])
    frame(clock)
    game.detail(true)

func tick(dt:float):
    clock+=dt
    if mode==DEMO and clock>=SHOTS[shot][0]:
        cut(shot+1,clock-SHOTS[shot][0])
    else:frame(clock)

func frame(time:float):
    var cam:Camera3D=game.camera
    if mode==TITLE:
        cam.global_position=Vector3(-.63+.12*sin(time*.13),1.72+.044*sin(time*.22),23.98+.23*cos(time*.12))
        cam.look_at(Vector3(-2.91,2.88+.12*sin(time*.12),14.9))
        cam.fov=57.
    elif mode==DEMO:
        var s:Array=SHOTS[shot]
        var t:float=clampf(time/s[0],0.,1.)
        # Shorten the path around the hero frame without retiming cuts or the flyover.
        var eased:=lerpf(t,smoothstep(0.,1.,t),.56)
        var u:=.5+(eased-.5)*DEMO_MOTION
        var eye:Vector3=s[2]
        var target:Vector3=s[3]
        var heading:Vector3=(target-eye).normalized()
        var right:=heading.cross(Vector3.UP).normalized()
        var travel:float=s[4]
        match s[1]:
            ORBIT:eye=target+(eye-target).rotated(Vector3.UP,deg_to_rad(travel)*u)
            JIB:eye+=Vector3.UP*(u*travel)+right*(.21*sin(u*PI))
            DOLLY:eye+=heading*(travel*u)
            TRUCK:eye+=right*(travel*u)
        cam.global_position=eye
        cam.look_at(target+Vector3(s[7])*u,Vector3.FORWARD if shot==FLIGHT else Vector3.UP)
        cam.fov=s[5]
        # Keep sound and model on the very same approach clock.
        game.fly_past(time-3.91 if shot==FLIGHT else -8.)
        curtain.color=Color(0,0,0,1.-smoothstep(0.,.32,minf(time,s[0]-time)))
    game.detail()

func activate(choice:int):
    match choice:
        0:resume()
        1:toggle_demo()
        2:game.close_game()

func handle(event:InputEvent)->bool:
    var was_active:=mode!=WALK
    if event is InputEventKey and event.pressed and not event.echo:
        var code:int=event.physical_keycode
        if code==KEY_F10:
            toggle_demo()
            return true
        if code==KEY_HOME and mode==WALK:
            open_title(true)
            return true
        if mode==WALK:return false
        if code in [KEY_M,KEY_F11,KEY_F12]:return false
        if mode==DEMO:
            if code==KEY_ESCAPE:toggle_demo()
        else:
            match code:
                KEY_UP,KEY_W:title.change(title.selected-1)
                KEY_DOWN,KEY_S:title.change(title.selected+1)
                KEY_ENTER,KEY_KP_ENTER,KEY_SPACE:activate(title.selected)
                KEY_ESCAPE:
                    if title.returning:resume()
                    else:title.change(2)
    elif mode==TITLE and (event is InputEventMouseMotion or event is InputEventMouseButton):
        var i:=title.option_at(event.position)
        if event is InputEventMouseMotion:
            if i>=0:title.change(i)
            if not game.automation:Input.set_default_cursor_shape(Input.CURSOR_POINTING_HAND if i>=0 else Input.CURSOR_ARROW)
        elif event.button_index==MOUSE_BUTTON_LEFT and event.pressed and i>=0:activate(i)
    return was_active

