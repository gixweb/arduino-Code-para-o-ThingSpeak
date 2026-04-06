#include <WiFi.h>
#include <ThingSpeak.h>
#define THINGSPEAK_URL "api.thingspeak.com"

// Network parameters
const char* ssid     = "a25degigi";
const char* password = "seilaporra";

// ThingSpeak information
char thingSpeakAddress[] = "184.106.153.149";
unsigned long channelID = 3321283;
char* readAPIKey = "75QGL1ZJLU61EJQL";
char* writeAPIKey = "17G4FAGSVYW709O9";
const unsigned long postingInterval = 120L * 1000L;
unsigned int dataFieldOne = 1;

WiFiClient client;
int sensorPin = 2;
unsigned long lastTime = 0;
unsigned long timerDelay = 30000;


void setup() {
  Serial.begin(115200);
  delay(2000);
  pinMode(sensorPin, INPUT);

  // Conexão WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao WiFi");

  WiFi.setSleep(false); // Impede que o WiFi entre em dormência
  delay(100);

  Serial.println("Iniciando conexao...");
  WiFi.begin(ssid, password);

  if(WiFi.status() == WL_CONNECTED){
    Serial.println("\n--- CONECTADO DE FATO ---");
    Serial.print("Endereço IP: ");
    Serial.println(WiFi.localIP()); // Se aparecer 0.0.0.0, a conexão falhou
    Serial.print("Sinal (RSSI): ");-
    Serial.println(WiFi.RSSI());    // Mostra a força do sinal
    ThingSpeak.begin(client);
  } else {
    Serial.println("\nFalha real na conexão.");
  }

}

void loop() {
  int estado = digitalRead(sensorPin);

  if (estado == HIGH) {
    Serial.println("Escuro");
  } else {
    Serial.println("Claro");
  }
  
  // Apenas envia se passar o tempo do timer
  if ((millis() - lastTime) > timerDelay) {
    
    // Se o WiFi caiu, tenta reconectar antes de enviar
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi caiu! Tentando reconectar...");
      WiFi.begin(ssid, password);
      int cont = 0;
      while (WiFi.status() != WL_CONNECTED && cont < 10) {
        delay(500);
        cont++;
      }
    }
  
  if (WiFi.status() == WL_CONNECTED) {
    int valorParaEnviar = (estado == HIGH) ? 0 : 1;

    Serial.println("Tentando enviar para o ThingSpeak...");
    int x = ThingSpeak.writeField(channelID, 1, valorParaEnviar, writeAPIKey);

      if (x == 200) {
      Serial.println("SUCESSO! O ThingSpeak recebeu.");
    } else {
      Serial.print("FALHA! Erro HTTP: ");
      Serial.println(x);
    }

    Serial.println("Tentando enviar para ThingSpeak...");

  }
    lastTime = millis();
  }
  delay(1000);
}
