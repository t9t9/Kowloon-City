# Fixed UV atlas for enamel street signs, labels, transit plates and handwritten prices.
Add-Type -AssemblyName System.Drawing
$entries=@(
  @('九龍城寨','KOWLOON  WALLED  CITY','龍津道    •    南門','#cfc0a0','#6b2115'),
  @('雲吞麵','NOODLES   $  8','鮮蝦雲吞  •  牛腩麵','#761f13','#f4deb6'),
  @('涼茶','HERBAL  TEA','廿四味    五花茶','#20483d','#f6df9e'),
  @('公 共 小 巴','PUBLIC  LIGHT  BUS','九龍城    •    16 座','#e1d2b2','#762021'),
  @('豉油','SUPERIOR   SOY','釀製   •   上等','#d9aa57','#57231e'),
  @('辣醬','CHILLI   SAUCE','香辣   •   調味','#a93921','#ffe3ad'),
  @('五香','FIVE  SPICES','香港   •   製造','#446b5a','#fae7ba'),
  @('白花油','WHITE   FLOWER','外 用 藥 油','#eee1c2','#214366'),
  @('營業中','W E L C O M E','早上六時 至 深夜','#902b1c','#faebc5'),
  @('天 台','R O O F','小心梯級  ↑','#274846','#e3dec0'),
  @('出口','E X I T','往  南  門','#254f42','#f5f0ca'),
  @('龍津道','LUNG  TSUN  ROAD','九龍城區   •   39','#dfdcce','#20282c'),
  @('茶餐廳','M I L K   T E A','蛋撻   •   西多士','#dfa64f','#701c15'),
  @('新鮮蔬果','FRESH  FRUIT','每日直送  •  時令','#c5ad75','#3f4931'),
  @('九 龍 城','KOWLOON   CITY','旺角  •  九龍城','#23292c','#f3c687'),
  @('鐘錶修理','R A D I O   &   T V','家庭電器   •   維修','#35424b','#e6dabe')
)
$atlas=[Drawing.Bitmap]::new(3072,2048)
$g=[Drawing.Graphics]::FromImage($atlas)
$g.SmoothingMode='HighQuality'
$g.TextRenderingHint='AntiAliasGridFit'
$center=[Drawing.StringFormat]::new()
$center.Alignment=$center.LineAlignment='Center'
$center.FormatFlags='NoWrap'
for ($i=0;$i -lt 16;$i++) {
    $x=768*($i%4)
    $y=512*[math]::Floor($i/4)
    $cell=$entries[$i]
    $fg=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($cell[4]))
    $bg=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($cell[3]))
    $rule=[Drawing.Pen]::new($fg,5)
    $g.FillRectangle($bg,$x,$y,768,512)
    $g.DrawRectangle($rule,$x+25,$y+23,718,466)
    $rule.Width=2
    $g.DrawRectangle($rule,$x+34,$y+32,700,448)
    $g.DrawLine($rule,$x+94,$y+362,$x+674,$y+362)
    $h=[math]::Min(178,628/[math]::Max(1,([string]$cell[0]).Replace(' ','').Length))
    for ($line=0;$line -lt 3;$line++){
        $rect=[Drawing.RectangleF]::new($x+40,$y+@(49,261,370)[$line],688,@(219,100,94)[$line])
        $style=if($line -eq 1){'Arial Narrow'}else{'SimSun'}
        $font=[Drawing.Font]::new($style,@($h,46,46)[$line],[Drawing.FontStyle]::Bold,[Drawing.GraphicsUnit]::Pixel)
        $g.DrawString($cell[$line],$font,$fg,$rect,$center)
        $font.Dispose()
    }
    $rule.Dispose()
    $fg.Dispose()
    $bg.Dispose()
}
$atlas.Save((Join-Path $PSScriptRoot '..\Godot\assets\inscriptions.png'),[Drawing.Imaging.ImageFormat]::Png)
$g.Dispose()
$atlas.Dispose()
