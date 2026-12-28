using System;
using System.IO;
using System.IO.Compression;
using System.Net;
using System.Diagnostics;
using System.Reflection;
using System.Security.Cryptography;
using System.Drawing;
using System.Windows.Forms;
using System.Threading.Tasks;
[assembly:AssemblyVersion("0.2.0.0")]
class Launcher : Form {
 const string VersionName="0.2.0", RomHash="39B3982742429E9226DE6D1F3EB86ADB94FA54E77F416A635FA58A8E7C832093";
 static string home=AppDomain.CurrentDomain.BaseDirectory;
 static string root=Path.Combine(home,"Batman-NES-v"+VersionName);
 static string game=Path.Combine(root,"Batman-NES-v"+VersionName+".exe");
 static string cache=Path.Combine(root,"build");
 Label msg=new Label();
 ProgressBar bar=new ProgressBar();
 Button choose=new Button();
 bool busy;
 public Launcher(){
  Text="Batman NES  v"+VersionName;
  BackColor=Color.FromArgb(11,18,35);ForeColor=Color.White;
  ClientSize=new Size(520,260);StartPosition=FormStartPosition.CenterScreen;
  FormBorderStyle=FormBorderStyle.FixedSingle;MaximizeBox=false;
  Controls.Add(new Label{Text="BATMAN   /   NES",ForeColor=Color.Gold,Font=new Font("Segoe UI",22,FontStyle.Bold),Left=28,Top=22,Width=448,Height=46});
  msg.SetBounds(30,83,460,74);msg.Font=new Font("Segoe UI",11);
  msg.Text="Choisis ta ROM japonaise (.nes) ou dépose-la ici.\nLa première préparation nécessite Internet.\nTa ROM reste sur ton PC.";
  Controls.Add(msg);
  choose.SetBounds(30,170,460,48);choose.FlatStyle=FlatStyle.Flat;choose.BackColor=Color.Gold;choose.ForeColor=Color.Black;
  choose.Font=new Font("Segoe UI",11,FontStyle.Bold);choose.Text="Choisir la ROM";
  Controls.Add(choose);AcceptButton=choose;
  bar.SetBounds(30,180,460,17);bar.Style=ProgressBarStyle.Marquee;bar.Visible=false;Controls.Add(bar);
  choose.Click+=delegate{using(var f=new OpenFileDialog{Filter="ROM NES (*.nes)|*.nes",InitialDirectory=home})if(f.ShowDialog()==DialogResult.OK)Prepare(f.FileName);};
  AllowDrop=true;
  DragEnter+=(s,e)=>{if(!busy&&e.Data.GetDataPresent(DataFormats.FileDrop))e.Effect=DragDropEffects.Copy;};
  DragDrop+=(s,e)=>{if(!busy)Prepare(((string[])e.Data.GetData(DataFormats.FileDrop))[0]);};
  FormClosing+=(s,e)=>{if(busy)e.Cancel=true;};
  Shown+=delegate{
   var args=Environment.GetCommandLineArgs();
   if(File.Exists(game)){Play();return;}
   if(args.Length>1){Prepare(Path.GetFullPath(args[1]));return;}
   foreach(string p in Directory.GetFiles(home,"*.nes"))if(Valid(p)){Prepare(p);return;}
  };
 }
 static string Hash(string p){using(var h=SHA256.Create())using(var f=File.OpenRead(p))return BitConverter.ToString(h.ComputeHash(f)).Replace("-","");}
 static bool Valid(string p){return File.Exists(p)&&new FileInfo(p).Length==262160&&Hash(p)==RomHash;}
 void Play(){Process.Start(new ProcessStartInfo(game){WorkingDirectory=root,UseShellExecute=false});Close();}
 void Status(string text){BeginInvoke((Action)(()=>msg.Text=text));}
 async void Prepare(string rom){
  if(busy)return;
  try{
   if(!Valid(rom)){msg.Text="ROM incompatible. Choisis la version japonaise NES non modifiée au format .nes.";return;}
   busy=true;choose.Visible=false;bar.Visible=true;
   await Task.Run(()=>Build(rom));busy=false;Play();
  }catch(Exception e){busy=false;bar.Visible=false;choose.Visible=true;msg.Text="Préparation interrompue. "+e.Message;MessageBox.Show(this,e.Message,Text);}
 }
 static void Unpack(Stream data,string folder){
  Directory.CreateDirectory(folder);
  using(var zip=new ZipArchive(data,ZipArchiveMode.Read))foreach(var entry in zip.Entries){
   string path=Path.GetFullPath(Path.Combine(folder,entry.FullName));
   if(!path.StartsWith(Path.GetFullPath(folder)+Path.DirectorySeparatorChar,StringComparison.OrdinalIgnoreCase))throw new IOException("Archive invalide");
   if(entry.Name.Length==0)continue;
   Directory.CreateDirectory(Path.GetDirectoryName(path));entry.ExtractToFile(path,true);
  }
 }
 void Build(string rom){
  Status("1 / 5    Préparation de Python portable…");
  Directory.CreateDirectory(cache);
  using(var data=Assembly.GetExecutingAssembly().GetManifestResourceStream("patch.zip"))Unpack(data,root);
  string z=Path.Combine(cache,"python.zip"),python=Path.Combine(cache,"python");
  const string sum="7D2650FD9D1B9D002D4A315D5F354247FD6A44F30517C7EF577B08F57A0FB6D9";
  ServicePointManager.SecurityProtocol=SecurityProtocolType.Tls12;
  if(!File.Exists(z)||Hash(z)!=sum)using(var web=new WebClient())web.DownloadFile("https://www.python.org/ftp/python/3.13.5/python-3.13.5-embed-amd64.zip",z);
  if(Hash(z)!=sum)throw new IOException("Archive Python incorrecte.");
  using(var data=File.OpenRead(z))Unpack(data,python);
  File.AppendAllText(Path.Combine(python,"python313._pth"),"\r\n..\\..\r\n");
  var start=new ProcessStartInfo(Path.Combine(python,"python.exe"),"-u build.py \""+rom+"\""){WorkingDirectory=root,UseShellExecute=false,CreateNoWindow=true,RedirectStandardOutput=true,RedirectStandardError=true};
  string log=Path.Combine(cache,"installation.log");
  using(var file=new StreamWriter(log))using(var child=new Process{StartInfo=start}){
   DataReceivedEventHandler receive=(s,e)=>{if(e.Data==null)return;lock(file){file.WriteLine(e.Data);file.Flush();}
    if(e.Data.StartsWith("["))Status(e.Data+"\n\nLaisse cette fenêtre ouverte, le jeu démarrera automatiquement.");
   };
   child.OutputDataReceived+=receive;child.ErrorDataReceived+=receive;
   child.Start();child.BeginOutputReadLine();child.BeginErrorReadLine();child.WaitForExit();
   if(child.ExitCode!=0||!File.Exists(game))throw new IOException("Détails dans "+log);
  }
 }
 [STAThread]static void Main(){Application.EnableVisualStyles();Application.Run(new Launcher());}
}
