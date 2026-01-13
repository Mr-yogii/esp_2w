#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "****";
const char* password = "********";

ESP8266WebServer server(80);

int IN1 = D1;
int IN2 = D2;
int IN3 = D5;
int IN4 = D6;
int BUZZER = D7;

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;600&display=swap" rel="stylesheet">
    <style>
        body {
            margin: 0; height: 100vh; display: flex; justify-content: center;
            align-items: center; background: linear-gradient(135deg,#0f2027,#203a43,#2c5364);
            font-family: 'Inter', sans-serif; color: white; overflow: hidden;
            user-select: none; -webkit-user-select: none;
        }
        .panel {
            background: rgba(255,255,255,0.1); backdrop-filter: blur(15px);
            border-radius: 20px; padding: 30px 40px; box-shadow: 0 20px 40px rgba(0,0,0,0.4);
            text-align: center; border: 1px solid rgba(255,255,255,0.1);
        }
        h2 { margin-bottom: 20px; font-weight: 600; text-transform: uppercase; letter-spacing: 2px; }
        .grid {
            display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 15px;
            align-items: center; justify-items: center;
        }
        .btn {
            width: 90px; height: 90px; border-radius: 50%; border: none;
            font-size: 16px; font-weight: bold; background: rgba(255,255,255,0.15);
            color: white; box-shadow: 0 10px 25px rgba(0,0,0,0.3);
            transition: 0.1s; cursor: pointer; outline: none;
        }
        .btn:active, .btn.active {
            transform: scale(0.9); background: #00d2ff; box-shadow: 0 0 20px #00d2ff;
        }
        .stop-btn { background: #ff4b5c !important; }
        .horn {
            margin-top: 25px; width: 100%; height: 55px; border-radius: 30px;
            font-size: 20px; background: #ff9f43; box-shadow: 0 10px 25px rgba(255,159,67,0.4);
        }
    </style>
</head>
<body>
    <div class="panel">
        <h2>Robot Control</h2>
        <div class="grid">
            <div></div>
            <button class="btn" onmousedown="hold('forward')" onmouseup="rel()" ontouchstart="hold('forward')" ontouchend="rel()">FORWARD</button>
            <div></div>
            
            <button class="btn" onmousedown="hold('left')" onmouseup="rel()" ontouchstart="hold('left')" ontouchend="rel()">LEFT</button>
            <button class="btn stop-btn" onclick="hold('stop')">STOP</button>
            <button class="btn" onmousedown="hold('right')" onmouseup="rel()" ontouchstart="hold('right')" ontouchend="rel()">RIGHT</button>
            
            <div></div>
            <button class="btn" onmousedown="hold('backward')" onmouseup="rel()" ontouchstart="hold('backward')" ontouchend="rel()">BACK</button>
            <div></div>
        </div>
        <button class="btn horn" onmousedown="hold('horn')" onmouseup="hold('hornOff')" ontouchstart="hold('horn')" ontouchend="hold('hornOff')">HORN</button>
    </div>

    <script>
        // Prevents double firing on mobile
        function hold(command) {
            event.preventDefault(); 
            console.log("Sending: " + command);
            fetch('/' + command).catch(err => console.log("Server not reachable"));
        }

        function rel() {
            event.preventDefault();
            console.log("Sending: stop");
            fetch('/stop').catch(err => console.log("Server not reachable"));
        }
    </script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(9600);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.println(WiFi.localIP());

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  stopMotors();
  digitalWrite(BUZZER, LOW);

  server.on("/", handleRoot);
  server.on("/forward", [](){ forward(); server.send(200, "text/plain", "OK"); });
  server.on("/backward", [](){ backward(); server.send(200, "text/plain", "OK"); });
  server.on("/left", [](){ left(); server.send(200, "text/plain", "OK"); });
  server.on("/right", [](){ right(); server.send(200, "text/plain", "OK"); });
  server.on("/stop", [](){ stopMotors(); server.send(200, "text/plain", "OK"); });
  server.on("/horn", [](){ digitalWrite(BUZZER, HIGH); server.send(200, "text/plain", "ON"); });
  server.on("/hornOff", [](){ digitalWrite(BUZZER, LOW); server.send(200, "text/plain", "OFF"); });

  server.begin();
}

void loop() {
  server.handleClient();
}
