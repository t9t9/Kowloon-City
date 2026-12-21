extends Control
# The title lettering is drawn from original outlines in tools/harbour_type.py.
const INK=preload("res://assets/KaiTakBrush.ttf")
const RICE=Color("ffeace")
const RED=Color("ed4931")
const FAINT=Color("beb7a9")
const LABELS=["탐험 시작","건축 시연","게임 종료"]
var game
var selected:=0
var elapsed:=0.
var active:=0.
var returning:=false
var seal:=SystemFont.new()

func setup(g):
    game=g
    seal.font_names=PackedStringArray(["Microsoft JhengHei","Malgun Gothic","Noto Sans CJK TC"])
    seal.font_weight=800
    mouse_filter=MOUSE_FILTER_IGNORE
    set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)

func unit()->float:
    return minf(size.x/1920.,size.y/1080.)

func origin()->Vector2:
    return Vector2(size.x*.084,size.y*.497-290.*unit())

func button_area(i:int)->Rect2:
    return Rect2(0,362+76*i,374,71)

func option_at(p:Vector2)->int:
    var local:=(p-origin())/unit()
    for i in 3:
        if button_area(i).has_point(local):return i
    return -1

func enter(resume:bool):
    returning=resume
    selected=0
    active=0.
    elapsed=0.
    show()
    queue_redraw()

func change(i:int):
    selected=posmod(i,3)
    queue_redraw()

func _process(dt):
    if visible:
        elapsed+=dt
        active=lerpf(active,float(selected),1.-exp(-dt*25.))
        queue_redraw()

func label_at(font:Font,point:Vector2,txt:String,sz:int,ink:Color):
    draw_string(font,point,txt,HORIZONTAL_ALIGNMENT_LEFT,-1,sz,ink)

func _draw():
    if not game:return
    var scale_factor:=unit()
    var offset:=origin()
    draw_set_transform(offset,0.,Vector2.ONE*scale_factor)
    var shade:=Color(.008,.012,.012,.77)
    for i in 4:
        var p:=Vector2(175*i-8,186+sin(i*3.9)*5-i*2)
        var glyph:="구룡성채"[i]
        label_at(INK,p+Vector2(3,7),glyph,176,shade)
        label_at(INK,p,glyph,176,RICE)
    # Carved name seal.
    var stamp:=Vector2(718,65)
    draw_rect(Rect2(stamp,Vector2(43,81)),RED)
    draw_rect(Rect2(stamp+Vector2(3,3),Vector2(37,75)),Color("601f14"),false,1.5)
    for i in 2:
        label_at(seal,stamp+Vector2(6,34+33*i),"香港"[i],30,Color("310f08"))
    var x:=4.
    for ch in "KOWLOON WALLED CITY":
        label_at(INK,Vector2(x+1,250),ch,46,shade)
        label_at(INK,Vector2(x,248),ch,46,Color("edc48a"))
        x+=INK.get_string_size(ch,HORIZONTAL_ALIGNMENT_LEFT,-1,46).x+10.5
    var y:=398.+76.*active
    draw_colored_polygon(PackedVector2Array([Vector2(-1,y-13),Vector2(19,y),Vector2(-2,y+13)]),RED)
    for i in 3:
        var center:=398.+76.*i
        var current:=i==selected
        var ink:=RICE if current else FAINT
        var text:String="탐험 계속" if i==0 and returning else LABELS[i]
        label_at(game.hud.bold,Vector2(43,center+10),text,31,ink)
        if current:
            draw_line(Vector2(202,center),Vector2(274,center),Color("ed7055"),2.)
        var hotkey:="F10" if i==1 else ("Enter" if current else "")
        if hotkey!="":
            label_at(game.hud.font,Vector2(297,center+7),hotkey,20,Color("ffceac") if current else FAINT)
    draw_set_transform(Vector2(size.x*.084,size.y-69*scale_factor),0.,Vector2.ONE*scale_factor)
    var icon_color:=Color("ebc993") if game.sound.music_on else FAINT
    for i in 5:
        var wave:=(.57+.43*sin(4.*elapsed+1.57*i))*14. if game.sound.music_on else 0.
        draw_line(Vector2(5*i,-3-wave),Vector2(5*i,1+wave*.35),icon_color,2.6,true)
    label_at(game.hud.font,Vector2(38,2),"九龍夜雨   ·   구룡야우     [M]" if game.sound.music_on else "음악 꺼짐     [M]",19,Color("ddcfb7"))

