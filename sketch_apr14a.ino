#include <WiFi.h>
#include <ThingSpeak.h>
#define THINGSPEAK_URL "api.thingspeak.com"

const int pinoNTC = A4; // Pino analógico ligado ao sensor
float temperature;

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
  delay(1000);
  Serial.println("Lendo sensor NTC...");
}

void loop() {
  int leitura = analogRead(pinoNTC);
 
  float tensao = leitura * (3.3 / 4095.0);
  float resistencia = 10000.0 / (4095.0 / (float)leitura - 1.0);

  float logR = log(resistencia);
  float temperature = 1 / (0.001129148 + (0.000234125 * log(resistencia)) + (0.0000000876741 * pow(log(resistencia), 3)));
  temperature = temperature - 273.15; // Converter Kelvin para Celsius

  Serial.print("Leitura ADC: ");
  Serial.print(leitura);
  Serial.print(" | Temperatura: ");
  Serial.print(temperature);
  Serial.println(" C");

  delay(1000);
}