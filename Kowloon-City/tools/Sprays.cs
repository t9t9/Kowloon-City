// Deterministic RGBA atlas for broadleaf crowns. Draw at 2x coverage, leave
// transparent gutters, and preserve the twigs between clusters of leaves.
// From the project directory in PowerShell:
// & "$env:WINDIR\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /out:build\Sprays.exe tools\Sprays.cs
// .\build\Sprays.exe
using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;

class Sprays {
    static Graphics g;
    static Random rng=new Random(112486);
    static float R(float a,float b){return a+(b-a)*(float)rng.NextDouble();}
    static int Byte(float v){return Math.Max(0,Math.Min(255,(int)v));}
    static Color Green(float v,float ochre) {
        return Color.FromArgb(Byte((187+ochre)*v),Byte((203-ochre*.18f)*v),Byte((147-ochre*.44f)*v));
    }
    static PointF Offset(PointF p,float a,float l) {
        return new PointF(p.X+l*(float)Math.Cos(a),p.Y+l*(float)Math.Sin(a));
    }
    static bool Inside(PointF p,float inset) {
        return p.X>inset && p.Y>inset && p.X<512-inset && p.Y<512-inset;
    }
    static void Leaf(PointF a,float angle,float len,float width,float light) {
        PointF tip=Offset(a,angle,len);
        if(!Inside(tip,16)||!Inside(a,20))return;
        PointF waist=Offset(a,angle,len*.49f);
        float curl=R(-.4f,.4f);
        PointF u=Offset(waist,angle-1.57f,width*(1+curl)),v=Offset(waist,angle+1.57f,width*(1-curl));
        PointF baseMid=Offset(a,angle,len*.34f);
        PointF mid=Offset(waist,angle-1.57f,width*curl*.57f);
        float warmth=R(-16,32);
        using(GraphicsPath outline=new GraphicsPath()){
            outline.AddBezier(a,Offset(u,angle,-len*.32f),u,tip);
            outline.AddBezier(tip,v,Offset(v,angle,-len*.25f),a);
            using(LinearGradientBrush fill=new LinearGradientBrush(a,tip,Green(light*.71f,warmth),Green(light*1.18f,warmth)))
                g.FillPath(fill,outline);
            using(GraphicsPath side=new GraphicsPath()){
                side.AddBezier(a,Offset(u,angle,-len*.32f),u,tip);
                side.AddBezier(tip,mid,baseMid,a);
                using(SolidBrush b=new SolidBrush(Color.FromArgb(30,255,255,213)))g.FillPath(b,side);
            }
            using(Pen vein=new Pen(Color.FromArgb(91,235,249,171),.69f))g.DrawBezier(vein,a,baseMid,mid,tip);
        }
    }
    static void Twig(PointF a,float angle,float length,float size,float light,int style) {
        float curve=R(-.58f,.57f);
        int n=(style==1?8:6);
        PointF from=a;
        for(int i=0;i<n;i++){
            float k=(i+.5f)/n;
            float tilt=angle+curve*k;
            PointF to=Offset(from,tilt,length/n);
            if(!Inside(to,19)) break;
            using(Pen branch=new Pen(Color.FromArgb(134,116,77),2.17f-k*1.58f))g.DrawLine(branch,from,to);
            for(int s=-1;s<=1;s+=2) {
                float len=R(.64f,1.32f)*size*(1-.24f*k);
                float direction=tilt+s*R(.61f,1.48f)+R(-.38f,.38f);
                float width=len*R(.19f,.47f)*(style==1?.63f:1f);
                Leaf(to,direction,len,width,light*R(.7f,1.28f)*(.72f+.36f*k));
            }
            from=to;
        }
        Leaf(from,angle+curve,size*.96f,size*.32f,light);
    }
    static void Branch(int tile) {
        int style=tile%4;
        bool dense=tile>=4;
        int forks=dense?12:8;
        for(int i=0;i<forks;i++){
            // The individual stems grow from a common origin at the lower edge.
            float spread=(i+.4f)/forks;
            float angle=-2.48f+spread*1.81f+R(-.11f,.11f);
            float len=R(278,451)*(1-.41f*Math.Abs(2*spread-1));
            if(i%3==0)len*=.78f;
            float turn=R(-.48f,.48f);
            float value=R(.81f,1.11f);
            PointF from=new PointF(256,498);
            for(int j=0;j<8;j++){
                float k=(j+.5f)/8;
                float tilt=angle+turn*k;
                PointF to=Offset(from,tilt,len/8);
                if(!Inside(to,24))break;
                using(Pen pen=new Pen(Color.FromArgb(114,91,61),4.85f-3.61f*k))g.DrawLine(pen,from,to);
                if(j>=2 || (dense && j>0)){
                    float dir=tilt+R(.38f,1.38f)*((i+j)%2==0?1:-1);
                    float size=R(21,41)*(style==1?1.21f:style==3?.81f:1);
                    Twig(to,dir,R(52,116),size,value*(.73f+.39f*k),style);
                }
                from=to;
            }
        }
        // Soft irregular outer edge, never a crop at the edge of a tile.
        if(dense)for(int i=0;i<49;i++){
            float phi=R(0,6.283f);
            PointF c=Offset(new PointF(256,256),phi,R(16,167));
            Twig(c,phi+R(-.91f,.91f),R(36,86),R(18,33),R(.84f,1.24f),style);
        }
    }
    static void Main(){
        using(Bitmap atlas=new Bitmap(2048,1024,PixelFormat.Format32bppArgb))
        using(Graphics canvas=Graphics.FromImage(atlas)){
            canvas.InterpolationMode=InterpolationMode.HighQualityBicubic;
            for(int i=0;i<8;i++){
                using(Bitmap tile=new Bitmap(1024,1024,PixelFormat.Format32bppArgb)){
                    using(g=Graphics.FromImage(tile)){
                        g.SmoothingMode=SmoothingMode.AntiAlias;
                        g.ScaleTransform(2,2);
                        Branch(i);
                    }
                    canvas.DrawImage(tile,(i%4)*512,(i/4)*512,512,512);
                }
            }
            atlas.Save("Godot/assets/sprays.png",ImageFormat.Png);
        }
    }
}

