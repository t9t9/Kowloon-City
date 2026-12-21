extends RefCounted

# Eye, point of interest, vertical field of view, preferred daylight, caption.
# These cameras share the player's viewport, lighting, materials and LOD.
const EXTERIOR=11
const VIEWS=[
    [Vector3(88,9.7,57), Vector3(33,21.3,11), 50.,true,"동남쪽 모서리"],
    [Vector3(15.3,17.72,37.2), Vector3(14.2,17.5,26), 52.,true,"남쪽 발코니"],
    [Vector3(33.4,1.68,6.51), Vector3(41.15,12.06,-8.2), 76.,false,"동쪽 중정"],
    [Vector3(38.38,1.68,.24), Vector3(38.4,42,-.6), 68.,true,"건물 사이의 하늘"],
    [Vector3(9.95,33.2,8.45), Vector3(6.8,32.63,15.4), 63.,true,"옥상의 오후"],
    [Vector3(57,112,88), Vector3(0,13,0), 42.,true,"성채 전경"],
    [Vector3(36.67,13.88,6.73), Vector3(38.94,17.44,-8.5), 62.,false,"세대별 창과 철창"],
    [Vector3(-45.5,22.27,-36.7), Vector3(-35,17.1,-24.8), 51.,true,"서북쪽 증축부"],
    [Vector3(84,15.4,53), Vector3(31,19.2,10), 51.,false,"저녁의 동쪽 외벽"],
    [Vector3(38.35,1.68,6.44), Vector3(38.63,13.56,-8.4), 77.,true,"햇빛이 드는 중정"],
    [Vector3(-7.9625,1.58,29.085), Vector3(-7.9625,1.43,26.245), 39.,false,"남문 약방 진열창"],
    [Vector3(-139,126,80), Vector3(-2,10,3), 39.5,true,"성채와 주변 지형"],
    [Vector3(-93,1.73,67.6), Vector3(-40,19.45,16), 42.5,true,"서남쪽 공터"],
    [Vector3(-92.1,1.84,63.2), Vector3(-42,18.96,16.5), 45.5,false,"공터의 저녁"],
    [Vector3(-43,60,124), Vector3(6,1.4,59), 53.,true,"공원과 운동장"],
    [Vector3(40,53,42), Vector3(87,18,-14), 53.,true,"동쪽 주택 단지"],
    [Vector3(-78,48,3), Vector3(-32,15,-61), 47.,true,"산비탈과 북쪽 연립주택"],
    [Vector3(13,2.13,74), Vector3(-10,13,26), 57.,true,"산책로에서 본 남문"],
    [Vector3(-61,50,96), Vector3(-34,13.6,30), 59.,false,"해 질 녘의 골목과 공원"],
    [Vector3(-2,184,36), Vector3(0,0,9), 49.,true,"배치와 동선"]
]
