extends Node

# The three beds share a clock so moving under cover doesn't restart the rain.
const FOOTSTEP_GAIN := 0.70
const MUSIC_DB = -10.0
const ALLEY_DB = -17.0
const ROOF_DB = -22.0
var music_on := true
var music: AudioStreamPlayer
var rain: AudioStreamPlayer
var roof: AudioStreamPlayer
var fan: AudioStreamPlayer
var jet: AudioStreamPlayer3D
var jet_gain:=0.
var shoes: Array[AudioStream] = []
var voices: Array[AudioStreamPlayer] = []
var foot := 0
var variation := 0
var shelter := 0.0
var wet := 1.0
var rng := RandomNumberGenerator.new()

func player(track: AudioStream = null) -> AudioStreamPlayer:
    var voice := AudioStreamPlayer.new()
    add_child(voice)
    if track:
        voice.stream = track
        voice.volume_linear = 0.0
        voice.play()
    return voice

func _ready():
    music = player(preload("res://assets/nocturne.ogg"))
    rain = player(preload("res://assets/rain.wav"))
    roof = player(preload("res://assets/awning.wav"))
    fan = player(preload("res://assets/hum.wav"))
    jet=AudioStreamPlayer3D.new()
    jet.stream=preload("res://assets/airliner.wav")
    jet.attenuation_model=AudioStreamPlayer3D.ATTENUATION_DISABLED
    jet.panning_strength=1.32
    jet.volume_db=-80.
    add_child(jet)
    for i in 6:
        shoes.append(load("res://assets/step%d.wav" % i))
    for i in 4:
        voices.append(player())

func step(pace: float, running: bool = false):
    # Consecutive shoes use different transients. Keep previous tails during a run.
    var voice := voices[foot % voices.size()]
    variation = (variation + rng.randi_range(1, shoes.size()-1)) % shoes.size()
    voice.stream = shoes[variation]
    voice.pitch_scale = rng.randf_range(.895, .958) + .012 * (foot % 2)
    voice.volume_db = lerpf(-16.0, -10.75, smoothstep(.7, 4.6, pace)) + rng.randf_range(-.65,.65)
    voice.volume_db += linear_to_db(FOOTSTEP_GAIN if running else FOOTSTEP_GAIN * .8)
    voice.play()
    foot += 1

func update_mix(dt: float, indoors: bool, raining: bool):
    var fade := 1.0 - exp(-dt * 3.8)
    wet = lerpf(wet, float(raining), fade)
    shelter = lerpf(shelter, float(indoors), fade)
    if wet < .001: wet = 0.0
    rain.volume_linear = wet * db_to_linear(ALLEY_DB) * lerpf(1., .112, shelter)
    roof.volume_linear = wet * db_to_linear(ROOF_DB) * lerpf(.19, 1., shelter)
    fan.volume_linear = db_to_linear(lerpf(-34., -29., shelter))
    var level := lerpf(music.volume_linear, db_to_linear(MUSIC_DB) if music_on else 0., fade)
    music.volume_linear = level if level > .0005 else 0.

# Same world trajectory as the aircraft. Use radial airspeed rather than
# physics Doppler so cuts and teleports cannot create pitch spikes.
func flyover(dt:float, source:Vector3, listener:Vector3, pass_time:float):
    var delta:=source-listener
    var distance:=maxf(1.,delta.length())
    var radial:=Vector3(64.,-3.328,-20.8).dot(delta/distance)
    var envelope:=1.-smoothstep(3.1,6.2,absf(pass_time))
    var gain:=.44*envelope*minf(1.2,pow(148./distance,1.52))*lerpf(1.,.33,shelter)
    jet_gain=lerpf(jet_gain,gain,1.-exp(-dt*8.))
    if gain>0.:
        jet.global_position=source
        jet.pitch_scale=343./(343.+radial)
        if not jet.playing:jet.play()
    jet.volume_db=linear_to_db(maxf(jet_gain,.0001))
    if gain==0. and jet_gain<.00015 and jet.playing:
        jet.stop()

func shutdown():
    for voice in get_children():
        voice.stop()
        voice.stream = null

