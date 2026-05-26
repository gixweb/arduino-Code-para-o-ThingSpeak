#include <Servo.h>
const int PIN_TRIG = 4;
const int PIN_ECHO = 3;

const int PIN_BOTAO = 5;
const int PIN_LED_VERDE = 6;
const int PIN_LED_VERMELHO = 7;
const int PIN_BUZZER = 9;
const int PIN_SERVO = 8;


Servo portaServo;

void abrirPorta() {
  portaServo.write(90);
  delay(3000);
  portaServo.write(0);
}


void setup() {
  Serial.begin(9600);

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  pinMode(PIN_BOTAO, INPUT_PULLUP);

  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERMELHO, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  portaServo.attach(PIN_SERVO);
  portaServo.write(0);

  digitalWrite(PIN_LED_VERDE, LOW);
  digitalWrite(PIN_LED_VERMELHO, HIGH);

  Serial.println("Teste FlowSense: sistema completo");
}

void loop() {
  int estadoBotao = digitalRead(PIN_BOTAO);

  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(PIN_TRIG, LOW);

  long duracao = pulseIn(PIN_ECHO, HIGH, 30000);
  long distancia = duracao / 58;

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  if (estadoBotao == LOW) {
    digitalWrite(PIN_LED_VERDE, HIGH);
    digitalWrite(PIN_LED_VERMELHO, LOW);

    tone(PIN_BUZZER, 2000, 200);

    Serial.println("Botao pressionado: entrada liberada");
    abrirPorta();
  } else if (distancia > 0 && distancia < 20) {
    digitalWrite(PIN_LED_VERDE, HIGH);
    digitalWrite(PIN_LED_VERMELHO, LOW);

    tone(PIN_BUZZER, 1500, 150);

    Serial.println("Sensor detectou presenca: saida liberada");
    abrirPorta();
  } else {
    digitalWrite(PIN_LED_VERDE, LOW);
    digitalWrite(PIN_LED_VERMELHO, HIGH);
  }

  delay(300);
}
