#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>


const char* ssid = "NodeMCU_Control";
const char* password = "12345678";


ESP8266WebServer server(80);


Servo myServo;
int servoPin = D4;
int ledPin = D0;


// HTML with slider + AJAX
String webpage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Servo Slider Control</title>
  <style>
    body { text-align: center; font-family: Arial; }
    input[type=range] { width: 300px; }
    button {
      padding: 12px;
      margin: 10px;
      font-size: 16px;
      border-radius: 8px;
    }
  </style>
</head>
<body>


<h2>Servo Slider Control</h2>


<p>Angle: <span id="angle">90</span></p>
<input type="range" min="0" max="180" value="90" id="servoSlider"
oninput="updateServo(this.value)">


<h3>LED Control</h3>
<button onclick="ledOn()">LED ON</button>
<button onclick="ledOff()">LED OFF</button>


<script>
function updateServo(val) {
  document.getElementById("angle").innerHTML = val;
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/set?angle=" + val, true);
  xhr.send();
}


function ledOn() {
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/ledOn", true);
  xhr.send();
}


function ledOff() {
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/ledOff", true);
  xhr.send();
}
</script>


</body>
</html>
)rawliteral";


// Handlers
void handleRoot() {
  server.send(200, "text/html", webpage);
}


void handleServo() {
  if (server.hasArg("angle")) {
    int angle = server.arg("angle").toInt();
    angle = constrain(angle, 0, 180);
    myServo.write(angle);
    Serial.println(angle);
  }
  server.send(200, "text/plain", "OK");
}


void ledOn() {
  digitalWrite(ledPin, HIGH);
  server.send(200, "text/plain", "LED ON");
}


void ledOff() {
  digitalWrite(ledPin, LOW);
  server.send(200, "text/plain", "LED OFF");
}


void setup() {
  Serial.begin(115200);


  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);


  myServo.attach(servoPin);
  myServo.write(90);


  WiFi.softAP(ssid, password);
  Serial.println("AP Started");
  Serial.println(WiFi.softAPIP());


  server.on("/", handleRoot);
  server.on("/set", handleServo);
  server.on("/ledOn", ledOn);
  server.on("/ledOff", ledOff);


  server.begin();
}


void loop() {
  server.handleClient();
}

