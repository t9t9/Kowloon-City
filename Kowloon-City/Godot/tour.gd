extends Node
func capture(game):
    var base:=OS.get_cmdline_user_args()
    var dir:=base[base.find("--capture")+1]
    DirAccess.make_dir_recursive_absolute(dir)
    if base.has("--showcase"):
        await showcase(game,dir,base.has("--cover"))
        return
    var frames:=100 if game.light.path_traced else 31
    var route:=[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14]
    if base.has("--short"):route=[0,2,1]
    if base.has("--look"):
        frames=43
        route=[0,1,11,5,7,9]
    if base.has("--gallery"):
        frames=64
        route=[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14]
    if base.has("--hero"):
        frames=66
        route=[0,7,9]
    if base.has("--profile"):
        frames=128
        route=[0,11,7,9]
    if base.has("--architecture"):
        frames=55
        route=range(15,15+game.Architecture.EXTERIOR)
    if base.has("--surroundings"):
        frames=60
        route=range(15+game.Architecture.EXTERIOR,15+game.Architecture.VIEWS.size())
    if base.has("--spots"):
        frames=42
        route=[15,16,17,18,19,20,21,22,24]
    # Optional close-up series for a matched before/after pass. Each argument
    # after --angles is eye.xyz, target.xyz, vertical FOV and time (0/1/2).
    var angles: Array[PackedFloat64Array]=[]
    if base.has("--angles"):
        for s in base.slice(base.find("--angles")+1):
            var values:=s.split_floats(",")
            if values.size()==8:angles.append(values)
        frames=56
        route=range(angles.size())
    for j in route:
        if not angles.is_empty():
            var a:=angles[j]
            if not game.aerial:game.toggle_aerial()
            game.camera.global_position=Vector3(a[0],a[1],a[2])
            game.camera.look_at(Vector3(a[3],a[4],a[5]))
            game.camera.fov=a[6]
            game.light.afternoon=a[7]>1.5
            game.light.daylight=a[7]>.5
            game.light.raining=a[7]<.5
            game.light.weather()
            game.detail(true)
        elif j>=15:
            var view:Array=preload("res://architecture.gd").VIEWS[j-15]
            if not game.aerial:game.toggle_aerial()
            game.camera.global_position=view[0]
            game.camera.look_at(view[1])
            game.camera.fov=view[2]
            game.fly_past(0. if j==18 else -8.)
            game.light.afternoon=j>=15+game.Architecture.EXTERIOR
            game.light.daylight=view[3]
            game.light.raining=not view[3]
            game.light.weather()
            game.detail(true)
        elif j<9: game.go(j)
        elif j==9:
            game.toggle_aerial()
        elif j==10:
            game.toggle_aerial()
            game.camera.fov=76
            game.place(Vector3(.24,.086,15.56),Vector3(-.64,5.41,7.77))
        elif j==11:
            game.place(Vector3(.28,.06,5.59),Vector3(.71,6.85,-4.81))
        elif j==12:
            game.go(0)
            game.hud.visible=true
            game.pause_game(true)
        elif j==13:
            game.pause_game(false)
            game.hud.visible=false
            game.light.daylight=true
            game.light.raining=false
            game.light.weather()
            game.place(Vector3(32,2,33),Vector3(0,11,20))
        else:
            game.light.ultra=false
            game.light.balanced=true
            game.light.quality()
            game.go(0)
        for i in 25: await RenderingServer.frame_post_draw
        var before:=Time.get_ticks_usec()
        for k in frames: await RenderingServer.frame_post_draw
        var frame_ms:=(Time.get_ticks_usec()-before)*.001/frames
        print("VIEW ",j+1," ",snappedf(frame_ms,.01)," ms/frame  ",snappedf(1000./frame_ms,.1)," fps")
        var file:=dir+"/%02d.png"%(j+1)
        var ok:=get_viewport().get_texture().get_image().save_png(file)
        print("CAPTURE ",file," status ",ok)
    await game.close_game()

func showcase(game,dir:String,cover:bool):
    var show=game.cinema
    show.open_title()
    for i in 64:await RenderingServer.frame_post_draw
    var view:=get_viewport().get_texture().get_image()
    view.save_png(dir+"/01.png")
    if not cover:
        show.toggle_demo()
        var index:=2
        for j in show.SHOTS.size():
            for moment in [.075,.5,.93]:
                show.cut(j,show.SHOTS[j][0]*moment)
                for i in 30:await RenderingServer.frame_post_draw
                get_viewport().get_texture().get_image().save_png(dir+"/%02d.png"%index)
                index+=1
    print("SHOWCASE complete")
    await game.close_game()
