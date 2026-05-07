#include <ESP8266WiFi.h>

const char* ssid = "ROBOT_CAR";
const char* password = "12345678";

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password);
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String req = client.readStringUntil('\r');
  client.flush();

  int mx=0,my=0,ax=0,ay=0,fire=0;

  if (req.indexOf("FIRE")!=-1) fire=1;

  int imx=req.indexOf("mx=");
  int imy=req.indexOf("my=");
  int iax=req.indexOf("ax=");
  int iay=req.indexOf("ay=");

  if(imx!=-1 && imy!=-1){
    mx = req.substring(imx+3, req.indexOf('&',imx)).toInt();
    my = req.substring(imy+3, req.indexOf('&',imy)).toInt();
  }

  if(iax!=-1 && iay!=-1){
    ax = req.substring(iax+3, req.indexOf('&',iax)).toInt();
    ay = req.substring(iay+3).toInt();
  }

  // Send to Arduino
  Serial.print(mx); Serial.print(",");
  Serial.print(my); Serial.print(",");
  Serial.print(ax); Serial.print(",");
  Serial.print(ay); Serial.print(",");
  Serial.println(fire);

  // ===== WEB UI =====
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");

  client.println(R"====(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{margin:0;background:black;color:white;font-family:sans-serif;}
.joy{width:160px;height:160px;border-radius:50%;background:#333;position:absolute;}
.stick{width:60px;height:60px;border-radius:50%;background:#0ff;position:absolute;top:50px;left:50px;}
#left{bottom:20px;left:20px;}
#right{bottom:20px;right:20px;}
#fire{position:absolute;top:20px;right:20px;width:80px;height:80px;border-radius:50%;background:red;color:white;}
</style>
</head>
<body>

<div id="left" class="joy"><div id="s1" class="stick"></div></div>
<div id="right" class="joy"><div id="s2" class="stick"></div></div>

<button id="fire" onclick="fire()">fire</button>

<script>
let mx=0,my=0,ax=0,ay=0;

function send(){
 fetch(`/data?mx=${mx}&my=${my}&ax=${ax}&ay=${ay}`);
}

function setup(id,stickId,cb){
 let joy=document.getElementById(id);
 let stick=document.getElementById(stickId);

 joy.addEventListener("touchmove",e=>{
  let r=joy.getBoundingClientRect();
  let x=e.touches[0].clientX-r.left-80;
  let y=e.touches[0].clientY-r.top-80;

  let d=Math.sqrt(x*x+y*y);
  if(d>70){x=x*70/d;y=y*70/d;}

  stick.style.left=(x+80-30)+"px";
  stick.style.top=(y+80-30)+"px";

  cb(x,y); send();
 });

 joy.addEventListener("touchend",()=>{
  stick.style.left="50px"; stick.style.top="50px";
  cb(0,0); send();
 });
}

setup("left","s1",(x,y)=>{mx=x;my=y;});
setup("right","s2",(x,y)=>{ax=x;ay=y;});

function fire(){fetch("/FIRE");}
</script>

</body>
</html>
)====");
}