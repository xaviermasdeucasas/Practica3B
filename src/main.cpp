#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>

const char* ssid = "ESP32_Practica3B";
const char* password = "12345678";

AsyncWebServer server(80);
AsyncWebSocket ws("/ws"); // Creamos el WebSocket en la ruta "/ws"

// --- Función que atiende los mensajes del WebSocket ---
void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type == WS_EVT_CONNECT) {
    Serial.printf("Cliente web conectado! ID: %u\n", client->id());
    client->text("¡Conectado! Esperando mensajes..."); 
  } 
  else if (type == WS_EVT_DISCONNECT) {
    Serial.printf("Cliente web desconectado. ID: %u\n", client->id());
  } 
  else if (type == WS_EVT_DATA) {
    // Si nos llega texto desde el botón de la web
    AwsFrameInfo *info = (AwsFrameInfo*)arg;
    if (info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT) {
      data[len] = 0; // Añadimos terminador
      Serial.printf("Mensaje recibido: %s\n", (char*)data);
      
      // Respondemos al instante
      client->text("¡Mensaje recibido alto y claro!");
    }
  }
}

void setup() {
  Serial.begin(115200);

  // 1. Iniciar SPIFFS
  if(!SPIFFS.begin(true)){
    Serial.println("Error montando SPIFFS");
    return;
  }

  // 2. Iniciar WiFi
  WiFi.softAP(ssid, password);
  Serial.println("\n--- PRACTICA 3B: WEBSOCKETS ---");
  Serial.print("Red: "); Serial.println(ssid);
  Serial.print("Contrasena: "); Serial.println(password);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  // 3. Configurar WebSockets
  ws.onEvent(onEvent);
  server.addHandler(&ws);

  // 4. Configurar la entrega del HTML
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(SPIFFS, "/index.html", "text/html");
  });

  server.begin();
}

void loop() {
  // Limpia los clientes que hayan cerrado el navegador para no saturar la memoria
  ws.cleanupClients(); 
}