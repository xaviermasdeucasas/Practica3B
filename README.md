# Práctica 3 Parte B - WebSockets ESP32

## Objetivo
Implementar comunicación bidireccional asíncrona en tiempo real entre un cliente (navegador web) y el microcontrolador ESP32 utilizando el protocolo WebSockets, superando las limitaciones de latencia de las peticiones HTTP tradicionales.

## Funcionamiento
* El ESP32 sirve la interfaz web (`index.html`) almacenada en SPIFFS.
* El cliente JavaScript establece una conexión `ws://` continua con el servidor.
* Al pulsar un botón en el cliente web, el mensaje viaja por el socket hacia el ESP32, que lo intercepta mediante un evento `WS_EVT_DATA`.
* El ESP32 procesa la información y responde instantáneamente a través del mismo canal, logrando una interacción fluida y sin recargas de página.