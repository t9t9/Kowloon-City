# Render the original shop names in fixed UV cells, with no dependency on system fonts at runtime.
Add-Type -AssemblyName System.Drawing
$dest = Join-Path $PSScriptRoot '..\Godot\assets'
$names = @('祥記雲吞麵','永安大藥房','永利士多','新光理髮','成興五金','萬興茶餐廳','同發冰室','九龍電器','聯發珠寶','南記茶樓','廣東飯店','龍城酒家','九龍城寨','天台','上樓','出口')
$white = [Drawing.Brushes]::White
$dim = [Drawing.Pen]::new([Drawing.Color]::FromArgb(164,164,164),3)
$light = [Drawing.Pen]::new([Drawing.Color]::White,5)
$center = [Drawing.StringFormat]::new()
$center.Alignment = $center.LineAlignment = [Drawing.StringAlignment]::Center
foreach($vertical in @($true,$false)) {
    $img = [Drawing.Bitmap]::new(2048,2048)
    if(!$vertical){$img.Dispose();$img=[Drawing.Bitmap]::new(4096,1024)}
    $g=[Drawing.Graphics]::FromImage($img)
    $g.Clear([Drawing.Color]::Black)
    $g.SmoothingMode='AntiAlias'
    $g.TextRenderingHint='AntiAliasGridFit'
    for ($i=0; $i -lt 16; $i++) {
        $name=$names[$i]
        $count=$name.Length
        if($vertical){
            $x=($i%8)*256; $y=[int][math]::Floor($i/8)*1024
            $g.DrawRectangle($dim,$x+10,$y+10,236,1004)
            foreach ($sx in @(22,234)){$g.DrawLine($light,$x+$sx,$y+35,$x+$sx,$y+989)}
            $em=[math]::Min(188,[math]::Floor(956/$count))
            for ($j=0;$j -lt $count;$j++){
                $p=[Drawing.Drawing2D.GraphicsPath]::new()
                $r=[Drawing.RectangleF]::new(($x+3),($y+29+$j*966/$count),250,(966/$count))
                $p.AddString([string]$name[$j],[Drawing.FontFamily]::new('SimSun'),0,$em,$r,$center)
                $g.DrawPath($light,$p);$p.Dispose()
            }
        }else{
            $x=($i%4)*1024; $y=[int][math]::Floor($i/4)*256
            $g.DrawRectangle($dim,$x+13,$y+13,998,230)
            $font = [Drawing.Font]::new('SimSun',[Math]::Min(196,[math]::Floor(928/$count)),[Drawing.FontStyle]::Bold,[Drawing.GraphicsUnit]::Pixel)
            for($j=0;$j -lt $count;$j++){
                $r=[Drawing.RectangleF]::new(($x+45+$j*934/$count),($y+1),(934/$count),250)
                $g.DrawString([string]$name[$j],$font,$white,$r,$center)
            }
            $font.Dispose()
        }
    }
    $f=if($vertical){'neon.png'}else{'boards.png'}
    $img.Save((Join-Path $dest $f),[Drawing.Imaging.ImageFormat]::Png)
    $g.Dispose();$img.Dispose()
}

