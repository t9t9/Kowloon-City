extends Control

var g
var minimal:=false
var stats:=false
var opening:=7.5
var notice:=""
var remaining:=0.
var font:=SystemFont.new()
var bold:=SystemFont.new()
var hover:=-1
var targets:Array[Rect2]=[]
var offset:=Vector2.ZERO
const IVORY=Color("f4e8ce")
const TEA=Color("a9c5b9")
const GOLD=Color("f4bb74")
const DARK=Color("10201f")
const RED=Color("ba4932")
const MAP_HINTS:=[
    "F10   건축 시연     /     Home   타이틀",
    "B   주변 경관     /     C   건축 감상",
    "Shift와 함께 누르면 이전 시점으로 갑니다.",
    "V를 누르면 원래 위치와 날씨로 돌아옵니다.",
]
const LIST_TOP:=193.
const CONTROL_STEP:=32.
const CONTROL_TOP:=542.
const PLACE_SIZE:=22
const PLACE_STEP:=38.
const STATUS_Y:=CONTROL_TOP+4*CONTROL_STEP+36.
const FOOTER_Y:=STATUS_Y+32.
const MENU_SIZE:=Vector2(1460,FOOTER_Y+42.)
const ACTION_TOP:=FOOTER_Y-65.
const HINT_STEP:=32.
var hint_start:=ACTION_TOP-36.-(MAP_HINTS.size()-1)*HINT_STEP

func setup(game):
    g=game
    font.font_names=PackedStringArray(["Malgun Gothic","Microsoft JhengHei","Noto Sans CJK KR"])
    bold.font_names=font.font_names
    bold.font_weight=700
    mouse_filter=MOUSE_FILTER_IGNORE
    set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
    var rows:=ceili(g.ROUTE.size()/2.)
    var list_height:=hint_start-40.-LIST_TOP
    var row_step:=minf(PLACE_STEP,floorf(list_height/rows))
    var first_y:=LIST_TOP+floorf((list_height-rows*row_step)*.5)
    for i in g.ROUTE.size():
        var x:=47. if i<rows else 289.
        targets.append(Rect2(x,first_y+(i%rows)*row_step,231,row_step-1.))
    targets.append(Rect2(49,ACTION_TOP,318,65))
    targets.append(Rect2(378,ACTION_TOP,142,65))

func menu(open:bool):
    hover=-1
    mouse_filter=MOUSE_FILTER_STOP if open else MOUSE_FILTER_IGNORE
    if open:opening=0.
    queue_redraw()

func _gui_input(e):
    if not g.paused:return
    if e is InputEventMouseMotion or e is InputEventMouseButton:
        var old:=hover
        hover=-1
        for i in targets.size():
            if targets[i].has_point(e.position-offset): hover=i
        if old!=hover:
            mouse_default_cursor_shape=CURSOR_POINTING_HAND if hover>=0 else CURSOR_ARROW
            queue_redraw()
        if e is InputEventMouseButton and e.button_index==MOUSE_BUTTON_LEFT and e.pressed:
            if hover==g.ROUTE.size()+1:g.close_game()
            elif hover==g.ROUTE.size():g.pause_game(false)
            elif hover>=0:g.go(hover)

func note(title:String):
    notice=title
    remaining=2.65
    opening=0
    queue_redraw()

func _process(dt):
    if not visible:return
    if (opening>0. or remaining>0.) and not g.paused:
        opening=maxf(0.,opening-dt)
        remaining=maxf(0.,remaining-dt)
        queue_redraw()
    if stats and Engine.get_process_frames()%18==0:queue_redraw()

func text_at(p:Vector2,s:String,sz:int,c:Color=IVORY,strong:=false):
    draw_string(bold if strong else font,p,s,HORIZONTAL_ALIGNMENT_LEFT,-1,sz,c)

func heading(p:Vector2,s:String,sz:int,alpha:float):
    text_at(p+Vector2(1,2),s,sz,Color(0,0,0,.8*alpha),true)
    text_at(p,s,sz,Color(IVORY,alpha),true)

func _draw():
    if not g:return
    if not g.paused:
        if minimal:return
        if stats:
            draw_rect(Rect2(32,28,850,54),Color(.02,.06,.07,.84))
            text_at(Vector2(52,64),"%d FPS     %s"%[Engine.get_frames_per_second(),g.light.settings_text()],23,TEA)
        var base:=Vector2(54,size.y-60)
        if opening>0:
            var a:=clampf(opening,0.,1.)
            draw_rect(Rect2(base+Vector2(-6,-63),Vector2(4,85)),Color(GOLD,a))
            heading(base+Vector2(18,-35),"구룡성채    /    남문 시장",29,a)
            heading(base+Vector2(18,8),"WASD  이동      마우스  시점      G  공터      P  공원      B  주변 경관      C  건축      V  항공      F10  시연      Tab  지도",21,a)
        elif remaining>0:
            heading(base,notice,24,clampf(remaining*2.4,0,1))
        return
    draw_rect(Rect2(Vector2.ZERO,size),Color(.019,.039,.042,.56))
    offset=(size-MENU_SIZE)*.5
    draw_set_transform(offset)
    draw_rect(Rect2(Vector2.ZERO,MENU_SIZE),Color("0d1a1af8"))
    draw_line(Vector2(560,54),Vector2(560,FOOTER_Y),Color("334743"),2)
    draw_rect(Rect2(48,54,66,66),RED)
    text_at(Vector2(54,81),"九龍",25,IVORY,true)
    text_at(Vector2(54,112),"城寨",25,IVORY,true)
    text_at(Vector2(139,84),"구룡성채",30,IVORY,true)
    text_at(Vector2(139,118),"산책 안내",21,TEA)
    text_at(Vector2(52,178),"단축키를 누르거나 장소를 클릭해 이동",22,GOLD,true)
    for i in g.ROUTE.size():
        var rect:=targets[i]
        if hover==i:draw_rect(rect,Color("25403b"))
        var baseline:=rect.get_center().y+8.
        text_at(Vector2(rect.position.x+9,baseline),str(i+1) if i<9 else ["0","−","G","P"][i-9],PLACE_SIZE,GOLD,true)
        text_at(Vector2(rect.position.x+44,baseline),g.ROUTE[i][2],PLACE_SIZE,IVORY,true)
    draw_line(Vector2(52,hint_start-34),Vector2(518,hint_start-34),Color("334743"),1.)
    for i in MAP_HINTS.size():
        text_at(Vector2(54,hint_start+i*HINT_STEP),MAP_HINTS[i],21,IVORY if i==0 else TEA)
    for i in [g.ROUTE.size(),g.ROUTE.size()+1]:
        draw_rect(targets[i],GOLD if hover==i else (IVORY if i==g.ROUTE.size() else Color("324743")))
        text_at(targets[i].position+Vector2(28,43),("계속 보기       Esc" if g.aerial else "계속 걷기       Esc") if i==g.ROUTE.size() else "종료",24,DARK if i==g.ROUTE.size() or hover==i else IVORY,true)
    text_at(Vector2(620,76),"구룡성채와 주변",29,IVORY,true)
    text_at(Vector2(1036,76),"북쪽  ↑     ·     현재 위치와 시선",20,TEA)
    # Keep markers and labels in the same local coordinates as the map.
    draw_set_transform(offset+Vector2(1024,250),0.,Vector2(.78,.78))
    var center:=Vector2.ZERO
    var m:=2.36
    draw_rect(Rect2(center-Vector2(356,191),Vector2(712,458)),Color("142627"))
    draw_rect(Rect2(center+Vector2(-110,-60)*m,Vector2(207,165)*m),Color("223836"))
    draw_rect(Rect2(center+Vector2(-110,-32)*m,Vector2(52,137)*m),Color("514939"))
    draw_rect(Rect2(center+Vector2(-58,38)*m,Vector2(40,67)*m),Color("514939"))
    draw_rect(Rect2(center+Vector2(-18,38)*m,Vector2(108,67)*m),Color("3c5041"))
    draw_rect(Rect2(center+Vector2(46,43)*m,Vector2(37,32)*m),Color("788061"),false,2.)
    for q in [-64,-22,18]:
        draw_rect(Rect2(center+Vector2(q-19,-54)*m,Vector2(38,10)*m),Color("6a796e"))
    for q in [-29,12]:
        draw_rect(Rect2(center+Vector2(76,q-17)*m,Vector2(12,34)*m),Color("6a796e"))
    draw_arc(center+Vector2(9,54)*m,7.3*m,0,TAU,24,Color("b7a47c"),3.,true)
    var path:=PackedVector2Array()
    for point in [Vector2(0,38),Vector2(-4,60),Vector2(-5,92),Vector2(23,97),Vector2(37,73),Vector2(28,63),Vector2(8,70)]:
        path.append(center+point*m)
    draw_polyline(path,Color("96a482"),3.,true)
    text_at(center+Vector2(-238,88),"G  공터",19,GOLD,true)
    text_at(center+Vector2(26,201),"P  공원",18,IVORY,true)
    text_at(center+Vector2(129,146),"운동장",16,IVORY)
    text_at(center+Vector2(-101,-139),"북쪽 연립주택",16,TEA)
    text_at(center+Vector2(219,0),"주택 단지",16,TEA)
    for s in [-1.,1.]:
        for d in [-1.,1.]:
            draw_rect(Rect2(center+Vector2(s*42.5-11.35,d*17.23-8.67)*m,Vector2(22.7,17.34)*m),Color("567068"))
            for pier in [30.0,49.86]:
                var width:=2.32 if pier<40. else 8.46
                draw_rect(Rect2(center+Vector2(s*pier-width*.5,d*5.25-3.3)*m,Vector2(width,6.6)*m),Color("55726b"))
            draw_rect(Rect2(center+Vector2(s*21.48-5.5,d*13.91-12.1)*m,Vector2(11,24.2)*m),Color("39514a"))
            draw_rect(Rect2(center+Vector2(s*8.-5.,d*16-10)*m,Vector2(10,20)*m),Color("536b60"))
        text_at(center+Vector2(38.4*s*m-24,5),"동쪽 뜰" if s>0 else "서쪽 뜰",16,TEA)
        draw_rect(Rect2(center+Vector2(9.45*s-3.5,-3.15)*m,Vector2(7,9.1)*m),Color("927554"))
    draw_line(center+Vector2(-6,3.1)*m,center+Vector2(6,3.1)*m,GOLD,4)
    text_at(center+Vector2(-17,-7),"중정",17,GOLD)
    text_at(center+Vector2(25,-31),"계단",15,GOLD)
    text_at(center+Vector2(-58,-31),"계단",15,GOLD)
    text_at(center+Vector2(-39,99),"남문 시장",17,IVORY)
    var edge:=PackedVector2Array()
    for point in [Vector2(-95,-33),Vector2(-64,-33),Vector2(-61,-24),Vector2(-61,26),Vector2(-53,33),Vector2(54,33),Vector2(61,28),Vector2(61,-33),Vector2(-64,-33)]:
        edge.append(center+point*m)
    draw_polyline(edge,Color("b5b79562"),3.,true)
    var here:=center+Vector2(g.actor.position.x,g.actor.position.z)*m
    var look:=Vector2(-sin(g.yaw),-cos(g.yaw))
    draw_circle(here,7,Color("ff7651"))
    draw_line(here,here+look*24,Color("ff9879"),4,true)
    draw_set_transform(offset)
    text_at(Vector2(620,CONTROL_TOP-36),"조작법",26,IVORY,true)
    var keys:=["WASD   이동  /  마우스   시점","Shift   달리기  /  Ctrl   천천히","Space   점프  /  F   손전등","1인칭 우클릭   확대  /  H   안내 숨기기","T   시간대  /  R   비  /  V   항공 시점","F2   성능  /  F5   울트라  /  F6   AO","F3   패스 트레이싱  /  F4   FPS","F11   전체 화면  /  F12   사진"]
    for i in keys.size():
        text_at(Vector2(620+404*floori(i/4.),CONTROL_TOP+CONTROL_STEP*(i%4)),keys[i],20,TEA)
    text_at(Vector2(620,CONTROL_TOP+4*CONTROL_STEP),"B · C · V    휠 확대·축소     왼쪽 드래그 이동     오른쪽 드래그 회전",20,IVORY)
    text_at(Vector2(1024,FOOTER_Y),"M   배경 음악     "+("九龍夜雨   재생 중" if g.sound.music_on else "꺼짐"),18,TEA)
    text_at(Vector2(620,STATUS_Y),g.light.settings_text(),22,GOLD,true)
    text_at(Vector2(620,FOOTER_Y),"현재 층    "+("옥상" if g.actor.position.y>31.1 else "%d층"%(floori((g.actor.position.y+.2)/3.5)+1)),18,TEA)

