#include <WiFi.h>
#include <WebServer.h>

// Configuración WiFi
const char* ssid = "AQUILES";          // Cambia por tu red WiFi
const char* password = "azumisalas";  // Cambia por tu contraseña

// Pin del LED (puedes cambiar por el pin que uses)
const int ledPin = 2;

// Crear objeto servidor web en puerto 80
WebServer server(80);

// Variable para el estado del LED
bool ledState = false;

// Página HTML principal
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Control LED ESP32</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #667eea 0%, #764ba2 100%);
            min-height: 100vh;
            display: flex;
            justify-content: center;
            align-items: center;
        }
        
        .container {
            background: rgba(255, 255, 255, 0.95);
            padding: 40px;
            border-radius: 20px;
            box-shadow: 0 20px 40px rgba(0, 0, 0, 0.1);
            text-align: center;
            max-width: 400px;
            width: 90%;
            backdrop-filter: blur(10px);
        }
        
        h1 {
            color: #333;
            margin-bottom: 10px;
            font-size: 2.2em;
        }
        
        .subtitle {
            color: #666;
            margin-bottom: 30px;
            font-size: 1.1em;
        }
        
        .led-status {
            margin: 30px 0;
            padding: 20px;
            border-radius: 15px;
            font-size: 1.2em;
            font-weight: bold;
            transition: all 0.3s ease;
        }
        
        .led-on {
            background: linear-gradient(135deg, #4facfe 0%, #00f2fe 100%);
            color: white;
            box-shadow: 0 10px 20px rgba(79, 172, 254, 0.3);
        }
        
        .led-off {
            background: linear-gradient(135deg, #ffecd2 0%, #fcb69f 100%);
            color: #333;
            box-shadow: 0 10px 20px rgba(252, 182, 159, 0.3);
        }
        
        .button-container {
            display: flex;
            gap: 20px;
            justify-content: center;
            flex-wrap: wrap;
        }
        
        .btn {
            padding: 15px 30px;
            font-size: 1.1em;
            font-weight: bold;
            border: none;
            border-radius: 50px;
            cursor: pointer;
            transition: all 0.3s ease;
            text-decoration: none;
            color: white;
            min-width: 120px;
            box-shadow: 0 10px 20px rgba(0, 0, 0, 0.1);
        }
        
        .btn:hover {
            transform: translateY(-3px);
            box-shadow: 0 15px 30px rgba(0, 0, 0, 0.2);
        }
        
        .btn-on {
            background: linear-gradient(135deg, #11998e 0%, #38ef7d 100%);
        }
        
        .btn-on:hover {
            background: linear-gradient(135deg, #0e8679 0%, #2dd468 100%);
        }
        
        .btn-off {
            background: linear-gradient(135deg, #ff6b6b 0%, #ee5a52 100%);
        }
        
        .btn-off:hover {
            background: linear-gradient(135deg, #ff5252 0%, #d32f2f 100%);
        }
        
        .info {
            margin-top: 30px;
            padding: 15px;
            background: rgba(102, 126, 234, 0.1);
            border-radius: 10px;
            font-size: 0.9em;
            color: #555;
        }
        
        @media (max-width: 480px) {
            .container {
                padding: 30px 20px;
            }
            
            h1 {
                font-size: 1.8em;
            }
            
            .button-container {
                flex-direction: column;
                align-items: center;
            }
            
            .btn {
                width: 100%;
                max-width: 200px;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🔆 Control LED</h1>
        <p class="subtitle">ESP32 Web Server</p>
        
        <div class="led-status %STATUS_CLASS%">
            <div>💡 LED: %LED_STATE%</div>
        </div>
        
        <div class="button-container">
            <a href="/led/on" class="btn btn-on">🟢 ENCENDER</a>
            <a href="/led/off" class="btn btn-off">🔴 APAGAR</a>
        </div>
        
        <div class="info">
            <strong>IP:</strong> %IP_ADDRESS%<br>
            <strong>Estado:</strong> Conectado a WiFi<br>
            <strong>Pin LED:</strong> GPIO %LED_PIN%
        </div>
    </div>
    
    <script>
        // Auto-refresh cada 5 segundos para mantener sincronizado el estado
        setTimeout(function(){
            location.reload();
        }, 5000);
    </script>
</body>
</html>
)rawliteral";

void setup() {
  // Inicializar comunicación serie
  Serial.begin(115200);
  
  // Configurar pin del LED como salida
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);  // LED apagado inicialmente
  
  // Conectar a WiFi
  WiFi.begin(ssid, password);
  Serial.println("Conectando a WiFi...");
  
  // Esperar conexión WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  
  // WiFi conectado
  Serial.println("");
  Serial.println("¡WiFi conectado!");
  Serial.print("Dirección IP: ");
  Serial.println(WiFi.localIP());
  Serial.println("Abre esta IP en tu navegador para controlar el LED");
  
  // Configurar rutas del servidor web
  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);
  server.on("/status", handleStatus);
  
  // Iniciar servidor
  server.begin();
  Serial.println("Servidor web iniciado en puerto 80");
}

void loop() {
  // Manejar peticiones del cliente
  server.handleClient();
}

// Función para la página principal
void handleRoot() {
  String html = htmlPage;
  
  // Reemplazar placeholders con valores actuales
  html.replace("%LED_STATE%", ledState ? "ENCENDIDO" : "APAGADO");
  html.replace("%STATUS_CLASS%", ledState ? "led-on" : "led-off");
  html.replace("%IP_ADDRESS%", WiFi.localIP().toString());
  html.replace("%LED_PIN%", String(ledPin));
  
  server.send(200, "text/html", html);
  Serial.println("Página principal servida");
}

// Función para encender LED
void handleLedOn() {
  digitalWrite(ledPin, HIGH);
  ledState = true;
  Serial.println("LED ENCENDIDO");
  
  // Redirigir a la página principal
  server.sendHeader("Location", "/");
  server.send(302);
}

// Función para apagar LED
void handleLedOff() {
  digitalWrite(ledPin, LOW);
  ledState = false;
  Serial.println("LED APAGADO");
  
  // Redirigir a la página principal
  server.sendHeader("Location", "/");
  server.send(302);
}

// Función para obtener estado (API JSON)
void handleStatus() {
  String json = "{";
  json += "\"led_state\":" + String(ledState ? "true" : "false") + ",";
  json += "\"led_pin\":" + String(ledPin) + ",";
  json += "\"ip_address\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"wifi_status\":\"connected\"";
  json += "}";
  
  server.send(200, "application/json", json);
}