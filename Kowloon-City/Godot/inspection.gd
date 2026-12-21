extends RefCounted
const MIN_FOV := 2.0
const MAX_FOV := 100.0

# Use the actual composition target, including the balcony and near-vertical
# lightwell views. Panning moves that target with the eye.
var pivot := Vector3.ZERO
var dragging := MOUSE_BUTTON_NONE
var cursor := Vector2.ZERO

func reset(target: Vector3):
    pivot = target
    dragging = MOUSE_BUTTON_NONE

func button(camera: Camera3D, event: InputEventMouseButton):
    var key := event.button_index
    if key == MOUSE_BUTTON_WHEEL_UP or key == MOUSE_BUTTON_WHEEL_DOWN:
        if event.pressed:
            var ticks := event.factor if event.factor > 0. else 1.
            var scale := pow(1.135, -ticks if key == MOUSE_BUTTON_WHEEL_UP else ticks)
            var half_height := tan(deg_to_rad(camera.fov) * .5) * scale
            camera.fov = clampf(2. * rad_to_deg(atan(half_height)), MIN_FOV, MAX_FOV)
    elif key == MOUSE_BUTTON_LEFT or key == MOUSE_BUTTON_RIGHT:
        if event.pressed and dragging == MOUSE_BUTTON_NONE:
            cursor = camera.get_viewport().get_mouse_position()
            dragging = key
        elif not event.pressed and dragging == key:
            dragging = MOUSE_BUTTON_NONE

func floor_height(eye: Vector3, high: bool) -> float:
    if not high: return .56
    # Keep the aerial camera above the northwest ridge.
    return 49. + 22.*smoothstep(82.,140.,-eye.z) + 21.*smoothstep(106.,152.,-eye.x)*smoothstep(0.,48.,-eye.z)

func motion(camera: Camera3D, pixels: Vector2, high: bool):
    if dragging == MOUSE_BUTTON_NONE or pixels.is_zero_approx(): return
    var eye := camera.global_position
    var offset := eye - pivot
    var radius := offset.length()
    var height := maxf(1., camera.get_window().size.y)
    var lens := tan(deg_to_rad(camera.fov)*.5)
    if dragging == MOUSE_BUTTON_LEFT:
        var axes := camera.global_basis
        var shift := (axes.y*pixels.y - axes.x*pixels.x) * (2.*radius*lens/height)
        shift.y = maxf(shift.y, floor_height(eye+shift, high) - eye.y)
        pivot += shift
        camera.global_position = eye + shift
    else:
        var radians := pixels * (3.5*sqrt(lens)/height)
        var heading := atan2(offset.x,offset.z) - radians.x
        var elev := asin(clampf(offset.y/radius,-1.,1.)) + radians.y
        var radial := Vector3(sin(heading),0.,cos(heading))
        # Preserve orbit radius even near a vertical view. Avoid the look_at pole.
        elev = clampf(elev,-1.569,1.569)
        var next := pivot + radius * radial * cos(elev)
        var limit := (floor_height(next,high) - pivot.y) / radius
        elev = maxf(elev, asin(clampf(limit,-.999998,.999998)))
        camera.global_position = pivot + radius*(radial*cos(elev) + Vector3.UP*sin(elev))
        camera.look_at(pivot)

func fly(camera: Camera3D, direction: Vector3, dt: float):
    if direction.is_zero_approx(): return
    var offset := camera.global_position - pivot
    var radial := Vector3(offset.x,0.,offset.z).rotated(Vector3.UP, direction.x * dt * .74)
    if direction.z:
        var r := radial.length()
        radial = radial.normalized()*clampf(r+direction.z*dt*23.,minf(r,37.),maxf(r,188.))
    var eye := pivot+radial
    var y := camera.global_position.y
    eye.y = clampf(y+direction.y*dt*26.,floor_height(eye,true),maxf(186.,y))
    camera.global_position = eye
    camera.look_at(pivot)

