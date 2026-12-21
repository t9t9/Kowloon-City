extends Node

# End-to-end Jolt sweeps through the actual level. Only the start of a separate
# scenario is placed directly. Each leg uses the same Rust motion as the player.
var g
var misses:=0
var ticks:=0
const DT:=1./120.

func tick(direction:Vector3, flags:int=4):
    await get_tree().physics_frame
    g.native.walk(g.actor,direction,flags,DT)
    ticks+=1

func start(p:Vector3):
    g.actor.position=p
    g.actor.velocity=Vector3.ZERO
    for i in 32:await tick(Vector3.ZERO)

func check(ok:bool,what:String):
    if not ok:
        misses+=1
        print("FAIL ",what," at ",g.actor.position)
    else:print("OK ",what," at ",g.actor.position)

func leg(x:float,z:float,height:float):
    var target:=Vector2(x,z)
    var stuck:=0
    var best:=1000.
    for i in 1300:
        var p:Vector3=g.actor.position
        var delta:=target-Vector2(p.x,p.z)
        if delta.length()<.086:break
        if delta.length()<best-.005:
            best=delta.length()
            stuck=0
        else:stuck+=1
        if stuck>88:
            for collision_index in g.actor.get_slide_collision_count():
                var col:KinematicCollision3D=g.actor.get_slide_collision(collision_index)
                var obstacle=col.get_collider()
                print("Blocked ",obstacle.get_path()," at ",obstacle.global_position," hit ",col.get_position()," normal ",col.get_normal())
            break
        var d:=delta.normalized()
        await tick(Vector3(d.x,0,d.y),4 if delta.length()>.85 else 0)
    for i in 18:await tick(Vector3.ZERO)
    var final:Vector3=g.actor.position
    var ok:=target.distance_to(Vector2(final.x,final.z))<.29 and absf(final.y-height)<.23
    if not ok:check(false,"reach "+str(Vector3(x,height,z)))
    return ok

func climb(side:float,y:float):
    var path:=[[7.06,3.12,0.],[7.06,-2.22,1.75],[8.95,-2.22,1.75],[8.95,3.12,3.5]]
    for step in path:
        if not await leg(side*step[0],step[1],y+step[2]):return false
    return true

func run(game):
    g=game
    for n in g.ROUTE.size():
        var pt:Vector3=g.ROUTE[n][0]
        await start(pt)
        check(g.actor.is_on_floor() and g.actor.position.distance_to(pt)<.22,"spawn "+str(n+1))
    await start(Vector3(.2,.1,32))
    await leg(.2,20,0.)
    await leg(.2,3.12,0.)
    check(await leg(7.06,3.12,0),"street to courtyard to stair")
    var crossed:=true
    for k in 9:
        if not await climb(1.,k*3.5):crossed=false; break
        if k==1:
            await leg(0.,3.12,7.)
            check(await leg(-11.53,3.12,7.),"bridge to west dwelling")
            await leg(7.06,3.12,7.)
    check(crossed,"all nine flights")
    if crossed:
        check(await leg(-8.94,3.12,31.5),"rooftop crossing")
        await leg(-8.94,-2.21,29.75)
        await leg(-7.06,-2.21,29.75)
        check(await leg(-7.06,3.12,28.),"descend west stairs")
    await start(Vector3(0,.1,4))
    check(await leg(0,-28,0),"north passage")
    await start(Vector3(0,.1,-4.61))
    await leg(14.49,-4.61,0)
    await leg(14.49,0,0)
    check(await leg(32,0,0),"cross lane")
    for side in [1.,-1.]:
        await start(Vector3(side*16.1,.086,0))
        check(await leg(side*38.4,0.,0.),"enter new light well")
        await leg(side*38.4,5.76,0.)
        await leg(side*38.4,-5.76,0.)
        await leg(side*38.4,0.,0.)
        check(await leg(side*61,0.,0.),"through arch to outer road")
        await leg(side*58.2,31.,0.)
        check(await leg(side*29.6,31.,0.),"walk around corner")
        check(await leg(side*29.6,10.,0.),"access side lane")
    await start(Vector3(0,.1,22.22))
    await leg(-4.34,22.22,0)
    check(await leg(-4.34,23.1,0),"noodle stall entry")
    for i in 132:await tick(Vector3.LEFT)
    check(g.actor.position.x> -6.7,"shop back wall")
    await start(Vector3(0,.1,4))
    await tick(Vector3.ZERO,2)
    for k in 34:await tick(Vector3.ZERO,0)
    check(g.actor.position.y>.5,"jump")
    for k in 100:await tick(Vector3.ZERO,0)
    check(g.actor.is_on_floor(),"land")
    await start(Vector3(-53,.11,0))
    check(await leg(-70.6,0.,0.),"west gate to open ground")
    await leg(-64.,3.,0.)
    await leg(-64.,27.,0.)
    await leg(-70.,36.,0.)
    await leg(-88.,58.,0.)
    check(await leg(-93.,62.6,0.),"cross former map edge to lot")
    await start(Vector3(-80,.24,9))
    check(await leg(-70.,12.,1.18),"climb rubble bank")
    await start(Vector3(0,.09,22.5))
    await leg(.26,39.,0.)
    check(await leg(-4.91,64.,0.),"market to park")
    await leg(-4.91,74.,0.)
    await leg(13.,74.,0.)
    await leg(37.,74.,0.)
    await leg(39.1,59.,0.)
    check(await leg(55.8,59.,0.),"basketball court gate")
    await start(Vector3(58,.12,0))
    await leg(62.,0.,0.)
    await leg(68.,0.,0.)
    check(await leg(69.,-20.,0.),"east estate pavement")
    print("PHYSICS ",ticks," ticks, ",misses," failed")
    get_tree().quit(1 if misses else 0)
