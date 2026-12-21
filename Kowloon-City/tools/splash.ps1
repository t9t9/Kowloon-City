# Offline typesetting for the boot screen, independent of the 3D renderer.
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.Drawing
$img=[Drawing.Bitmap]::new(1920,1080)
$g=[Drawing.Graphics]::FromImage($img)
$g.Clear([Drawing.ColorTranslator]::FromHtml('#0d1718'))
$g.TextRenderingHint='AntiAliasGridFit'
$g.SmoothingMode='AntiAlias'
$ink=[Drawing.Text.PrivateFontCollection]::new()
$ink.AddFontFile((Resolve-Path (Join-Path $PSScriptRoot '..\Godot\assets\KaiTakBrush.ttf')).Path)
function Write-TitleLine([string]$text,$family,[int]$size,[int]$y,[string]$color){
    $font=[Drawing.Font]::new($family,$size,[Drawing.FontStyle]::Regular,[Drawing.GraphicsUnit]::Pixel)
    $brush=[Drawing.SolidBrush]::new([Drawing.ColorTranslator]::FromHtml($color))
    $bounds=$g.MeasureString($text,$font)
    $g.DrawString($text,$font,$brush,[single](960-$bounds.Width/2),[single]$y)
    $brush.Dispose();$font.Dispose()
}
$line=[Drawing.Pen]::new([Drawing.ColorTranslator]::FromHtml('#995842'),2)
$g.DrawLine($line,792,387,1128,387)
Write-TitleLine '九  龍  城  寨' 'SimSun' 57 277 '#e38560'
Write-TitleLine '구룡성채' $ink.Families[0] 150 412 '#f5ebd5'
Write-TitleLine '비 내 리 는   저 녁' 'Malgun Gothic' 24 632 '#a8bab4'
$ink.Dispose()
Write-TitleLine '도시와 조명을 준비하고 있습니다' 'Malgun Gothic' 23 902 '#a8bab4'
$line.Dispose()
$img.Save((Join-Path $PSScriptRoot '..\Godot\assets\arrival.png'),[Drawing.Imaging.ImageFormat]::Png)
$g.Dispose();$img.Dispose()
