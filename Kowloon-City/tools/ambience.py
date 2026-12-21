"""Generate original mono and stereo sounds for the walk. No recordings."""
from pathlib import Path
import numpy as np, wave
from scipy import signal
assets=Path(__file__).resolve().parents[1]/'Godot'/'assets'
rand=np.random.default_rng(817)
hz=32000
def sound(name,values,level=.6):
    data=np.array(values).T
    with wave.open(str(assets/(name+'.wav')),'wb') as f:
        f.setparams((len(values),2,hz,len(values[0]),'NONE',''))
        f.writeframes(np.int16(np.clip(data/np.max(abs(data))*level,-1,1)*32767).tobytes())
def noise(length,low,high):
    wave=signal.sosfilt(signal.butter(2,(low,high),'band',fs=hz,output='sos'),rand.normal(size=length))
    return wave/wave.std()
def weather(name,seconds,roof):
    # Wide diffuse wash plus localized strikes on concrete, puddles and tin.
    # The two loops are coprime so the sheltered mix takes 19 minutes to repeat.
    t=np.arange(hz*seconds)/hz
    n=len(t)
    stereo=np.zeros((2,n))
    common=noise(n,85,370)
    for side in stereo:
        side+=.14*common+.27*noise(n,140,890)+.28*noise(n,740,3170)
        side+=.055*noise(n,55,130)+.24*noise(n,2700,10100)
    lin=np.arange(hz//9)/hz
    for kind,rate in enumerate([390,37,4] if not roof else [148,28,13]):
        # A bank of grains with fresh noise and resonances for each material.
        grains=[]
        for _ in range(132):
            a=rand.uniform
            f=a(620,4700) if kind<2 else a(345,1170)
            decay=a(120,400) if kind==0 else a(75,157) if kind==1 else a(30,90)
            u=lin[:min(len(lin),int(7*hz/decay))]
            body=noise(len(u),f*.63, min(f*2.3,12000))
            if kind and roof:
                for j in [1,1.58,2.37]:
                    body+=.56*np.sin(2*np.pi*f*j*u)
            elif kind:
                body+=.8*np.sin(2*np.pi*f*u*(1+u*a(2.,8.)))
            grains.append(body*np.exp(-decay*u)*(1-np.exp(-2600*u)))
        for j in range(round(rate*seconds)):
            grain=grains[rand.integers(len(grains))]
            offset=rand.integers(n)
            pan=rand.uniform(-.98,.98)
            gain=(.234,.419,.58)[kind]*rand.uniform(.19,1.24)**1.3
            for side,vol in zip(stereo,np.sqrt([1-pan,1+pan])):
                start=(offset+(0 if vol>1 else int(16*abs(pan))))%n
                k=min(n-start,len(grain))
                side[start:start+k]+=gain*vol*grain[:k]
                if k<len(grain):side[:len(grain)-k]+=gain*vol*grain[k:]
    if roof:
        sos=signal.butter(2,2200,'low',fs=hz,output='sos')
        stereo=signal.sosfilt(sos,np.pad(stereo,((0,0),(hz,0)),mode='wrap'),axis=1)[:,hz:]
    for k in range(2):
        stereo[k]+=.21*np.roll(stereo[1-k],1070+k*371)+.107*np.roll(stereo[k],3123)
    stereo*=1.+.095*np.cos(2*np.pi*3*t/seconds)+.082*np.sin(2*np.pi*5*t/seconds+.36)
    stereo=np.tanh(stereo*.349)
    # Turn the end of each shaped noise bed into a natural splice.
    size=hz//4
    angle=np.linspace(0.,np.pi*.5,size)
    stereo[:,:size]=stereo[:,-size:]*np.cos(angle)+stereo[:,:size]*np.sin(angle)
    stereo=stereo[:,:-size]
    sound(name,stereo,.87)

weather("rain",37.25,False)
weather("awning",31.25,True)

t=np.arange(8*hz)/hz
vent=.12*noise(t.size,52,140)+.08*noise(t.size,180,280)+.055*noise(t.size,520,820)
vent+=np.sin(2*np.pi*100*t)*.12 + np.sin(2*np.pi*149.5*t)*.076*(.6+.3*np.cos(.25*np.pi*t))
sound('hum',[vent],.56)

def shoe(i):
    # Rounded heel, sole compression and a delayed toe slap on rough paving.
    t=np.arange(int(hz*.49))/hz
    x=np.zeros_like(t)
    for delay,gain,base in [(0.,1.,rand.uniform(64,80)),(rand.uniform(.065,.094),.52,102)]:
        u=np.maximum(t-delay,0)
        f=base+rand.uniform(0,6)
        phase=2*np.pi*(f*u+1.02*(1-np.exp(-u*63)))
        thud=.79*np.sin(phase)+.34*np.sin(phase*1.61)
        env=(1-np.exp(-u*920))*np.exp(-u*25)
        x+=gain*env*(thud+.62*noise(t.size,72,186)+.33*noise(t.size,160,384))
        x+=gain*(1-np.exp(-u*1780))*np.exp(-u*55)*(.52*noise(t.size,465,1270)+.28*noise(t.size,1410,3530))
    slip=rand.uniform(.086,.142)
    x+=.157*noise(t.size,460,2400)*np.exp(-((t-slip)/.056)**2)
    for delay in rand.uniform(.018,.178,17):
        u=np.maximum(t-delay,0)
        x+=rand.uniform(.046,.132)*noise(t.size,850,4300)*(1-np.exp(-u*1830))*np.exp(-u*103)
    x+=.14*np.roll(x,635)+.08*np.roll(x,1620)
    x=np.tanh(x*1.11)
    x*=np.clip((.48-t)*17,0,1)*np.clip(t*3300,0,1)
    sound('step'+str(i),[x],.86)


for i in range(6):
    shoe(i)

