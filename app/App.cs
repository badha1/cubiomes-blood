using System;using System.Diagnostics;using System.Drawing;using System.IO;using System.Reflection;using System.Text;using System.Windows.Forms;
class App : Form {
  string engine = Path.Combine(Path.GetTempPath(), "cubiomes-engine-" + Process.GetCurrentProcess().Id + ".exe");
  string cfg = Path.Combine(Application.StartupPath, "cubiomes-ui.txt");
  Process job; int dark = 1, size = 10, right = 0; Color accent = Color.FromArgb(70,170,110);
  Panel side = new FlowLayoutPanel(); ListBox seeds = new ListBox(); PictureBox map = new PictureBox(); Label status = new Label();
  ComboBox structure, biome, dim, scale; TextBox sRad, bRad, count, seed, x, z; CheckBox large = new CheckBox();
  T Add<T>(string label, T c) where T : Control { side.Controls.Add(new Label{Text=label,AutoSize=true}); c.Width=230; side.Controls.Add(c); return c; }
  ComboBox Pick(string label, string items) { var c = new ComboBox{DropDownStyle=ComboBoxStyle.DropDownList}; c.Items.AddRange(items.Split(' ')); c.SelectedIndex=0; return Add(label,c); }
  Button Btn(string text, EventHandler on) { var b = new Button{Text=text,Height=34,FlatStyle=FlatStyle.Flat,Tag="accent"}; b.Click+=on; return Add("",b); }
  App() {
    Text="Cubiomes seed search (26.4)"; Width=1200; Height=800;
    var f=(FlowLayoutPanel)side; f.FlowDirection=FlowDirection.TopDown; f.WrapContents=false; f.AutoScroll=true; side.Width=265; side.Padding=new Padding(8);
    structure=Pick("Structure near 0,0","any village outpost monument mansion desert_pyramid jungle_temple swamp_hut igloo shipwreck ancient_city trial_chambers trail_ruins ruined_portal treasure stronghold");
    sRad=Add("Structure distance (blocks)",new TextBox{Text="300"});
    biome=Pick("Biome near 0,0","any plains desert forest taiga swamp jungle badlands savanna snowy_plains ice_spikes mushroom_fields cherry_grove meadow dark_forest flower_forest bamboo_jungle mangrove_swamp deep_dark pale_garden");
    bRad=Add("Biome distance (blocks)",new TextBox{Text="200"});
    count=Add("Number of seeds",new TextBox{Text="20"});
    large.Text="Large biomes"; Add("",large);
    Btn("Search seeds", delegate{Search();}); Btn("Stop", delegate{Stop();});
    seed=Add("Seed to view",new TextBox{Text="0"}); dim=Pick("Dimension","overworld nether end");
    x=Add("Center X",new TextBox{Text="0"}); z=Add("Center Z",new TextBox{Text="0"}); scale=Pick("Blocks per cell","4 16 64");
    Btn("Show map", delegate{ShowMap();});
    Btn("Light / dark", delegate{dark=1-dark;Style();}); Btn("Accent color", delegate{var d=new ColorDialog{Color=accent}; if(d.ShowDialog()==DialogResult.OK){accent=d.Color;Style();}});
    Btn("Text size", delegate{size=size>=14?9:size+1;Style();}); Btn("Move filters left / right", delegate{right=1-right;Style();});
    seeds.Dock=DockStyle.Bottom; seeds.Height=180; map.Dock=DockStyle.Fill; map.SizeMode=PictureBoxSizeMode.Zoom;
    status.Dock=DockStyle.Top; status.Height=28; status.Text="Choose filters, then Search seeds. Double-click a map to recenter.";
    Controls.Add(map); Controls.Add(seeds); Controls.Add(status); Controls.Add(side);
    seeds.SelectedIndexChanged+=delegate{ if(seeds.SelectedItem!=null){seed.Text=(string)seeds.SelectedItem;ShowMap();} };
    seeds.KeyDown+=(o,e)=>{ if(e.Control&&e.KeyCode==Keys.C&&seeds.SelectedItem!=null) Clipboard.SetText((string)seeds.SelectedItem); };
    map.MouseDoubleClick+=(o,e)=>Recenter(e.Location);
    using(var s=Assembly.GetExecutingAssembly().GetManifestResourceStream("engine.exe")) using(var o=File.Create(engine)) s.CopyTo(o);
    FormClosed+=delegate{Stop(); try{File.Delete(engine);}catch(Exception){}};
    try{var p=File.ReadAllText(cfg).Split(' '); dark=int.Parse(p[0]);size=int.Parse(p[1]);right=int.Parse(p[2]);accent=Color.FromArgb(int.Parse(p[3]));}catch(Exception){}
    Style();
  }
  void Style() {
    Color bg=dark==1?Color.FromArgb(24,28,34):Color.White, fg=dark==1?Color.WhiteSmoke:Color.Black, box=dark==1?Color.FromArgb(38,44,53):Color.FromArgb(240,242,245);
    Font=new Font("Segoe UI",size); BackColor=bg; ForeColor=fg; side.Dock=right==1?DockStyle.Right:DockStyle.Left;
    foreach(Control c in side.Controls){ if(c is Button){c.BackColor=accent;c.ForeColor=accent.GetBrightness()>0.5?Color.Black:Color.White;} else if(c is TextBox||c is ComboBox){c.BackColor=box;c.ForeColor=fg;} }
    seeds.BackColor=box; seeds.ForeColor=fg;
    try{File.WriteAllText(cfg,dark+" "+size+" "+right+" "+accent.ToArgb());}catch(Exception){}
  }
  Process Start(string args){ return Process.Start(new ProcessStartInfo(engine,args){UseShellExecute=false,CreateNoWindow=true,RedirectStandardOutput=true}); }
  void Stop(){ if(job!=null){ try{job.Kill();job.WaitForExit();}catch(Exception){} job=null; status.Text="Search stopped."; } }
  void Search(){
    int n,a,b; if(!int.TryParse(count.Text,out n)||!int.TryParse(sRad.Text,out a)||!int.TryParse(bRad.Text,out b)){status.Text="Distances and number of seeds must be whole numbers.";return;}
    if(structure.Text=="any"&&biome.Text=="any"){status.Text="Pick a structure or a biome first.";return;}
    Stop(); seeds.Items.Clear(); status.Text="Searching...";
    var p=Start("search 26.4 "+(large.Checked?1:0)+" "+n+" 0 "+structure.Text+" "+a+" "+biome.Text+" "+b); job=p;
    p.OutputDataReceived+=(o,e)=>{ if(IsHandleCreated) BeginInvoke((Action)delegate{ if(job!=p)return; if(e.Data==null){job=null;status.Text=seeds.Items.Count+" seeds found. Click one to see its map.";} else seeds.Items.Add(e.Data); }); };
    p.BeginOutputReadLine();
  }
  void ShowMap(){
    long s,cx,cz; if(!long.TryParse(seed.Text,out s)||!long.TryParse(x.Text,out cx)||!long.TryParse(z.Text,out cz)){status.Text="Seed, X and Z must be whole numbers.";return;}
    var p=Start("map 26.4 "+(large.Checked?1:0)+" "+s+" "+dim.Text+" "+cx+" "+cz+" "+scale.Text);
    var m=new MemoryStream(); p.StandardOutput.BaseStream.CopyTo(m); p.WaitForExit(); var d=m.ToArray();
    int i=0,lines=0; while(i<d.Length&&lines<3) if(d[i++]==10) lines++;
    if(d.Length-i<512*512*3){status.Text="The map could not be drawn.";return;}
    var img=new Bitmap(512,512); for(int py=0;py<512;py++)for(int px=0;px<512;px++){int k=i+(py*512+px)*3; img.SetPixel(px,py,Color.FromArgb(d[k],d[k+1],d[k+2]));}
    map.Image=img; status.Text="Seed "+s+", centered on "+cx+", "+cz;
  }
  void Recenter(Point at){
    double z0=Math.Min(map.Width,map.Height)/512.0; int sc=int.Parse(scale.Text); long cx,cz; if(z0<=0||!long.TryParse(x.Text,out cx)||!long.TryParse(z.Text,out cz))return;
    x.Text=(cx+(long)((at.X-map.Width/2.0)/z0/2*sc)).ToString(); z.Text=(cz+(long)((at.Y-map.Height/2.0)/z0/2*sc)).ToString(); ShowMap();
  }
  [STAThread] static void Main(){ Application.EnableVisualStyles(); Application.Run(new App()); }
}
