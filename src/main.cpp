/*
   ESP32 + Controle IR + 3 Servos + Motor/Vácuo
*/

#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <IRutils.h>
#include <ESP32Servo.h>

// ================= PINOS =================
const uint16_t RECV_PIN = 15;

const int SERVO1_PIN = 25;
const int SERVO2_PIN = 26;
const int SERVO3_PIN = 27;

const int MOTOR_PIN = 33;

// ================= OBJETOS =================
IRrecv irrecv(RECV_PIN);
decode_results results;

Servo servo1;
Servo servo2;
Servo servo3;

// ================= POSIÇÕES =================
int pos1 = 90;
int pos2 = 90;
int pos3 = 90;

int passo = 10;

// ================= CÓDIGOS IR =================
#define BTN_1        0xFF0CF3
#define BTN_2        0xFF18E7
#define BTN_3        0xFF5EA1

#define BTN_4        0xFF08F7
#define BTN_5        0xFF1CE3
#define BTN_6        0xFF5AA5

#define BTN_7        0xFF42BD
#define BTN_8        0xFF52AD
#define BTN_9        0xFF4AB5

#define BTN_POWER    0xFF45BA

#define BTN_UP       0xFF40BF
#define BTN_DOWN     0xFF19E6

// ================= FUNÇÕES =================
void resetarTudo() {
  pos1 = 90;
  pos2 = 90;
  pos3 = 90;

  servo1.write(pos1);
  servo2.write(pos2);
  servo3.write(pos3);

  digitalWrite(MOTOR_PIN, LOW);

  Serial.println("Sistema resetado!");
}

void moverServo1(int valor) {
  pos1 = constrain(pos1 + valor, 0, 180);
  servo1.write(pos1);

  Serial.print("Servo 1: ");
  Serial.println(pos1);
}

void moverServo2(int valor) {
  pos2 = constrain(pos2 + valor, 0, 180);
  servo2.write(pos2);

  Serial.print("Servo 2: ");
  Serial.println(pos2);
}

void moverServo3(int valor) {
  pos3 = constrain(pos3 + valor, 0, 180);
  servo3.write(pos3);

  Serial.print("Servo 3: ");
  Serial.println(pos3);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  irrecv.enableIRIn();

  servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);
  servo3.setPeriodHertz(50);

  servo1.attach(SERVO1_PIN, 500, 2400);
  servo2.attach(SERVO2_PIN, 500, 2400);
  servo3.attach(SERVO3_PIN, 500, 2400);

  pinMode(MOTOR_PIN, OUTPUT);

  resetarTudo();

  Serial.println("Sistema iniciado!");
}

// ================= LOOP =================
void loop() {

  if (irrecv.decode(&results)) {

    uint32_t codigo = results.value;

    Serial.print("Codigo recebido: 0x");
    Serial.println(codigo, HEX);

    switch (codigo) {

      case BTN_POWER:
        resetarTudo();
        break;

      // ===== SERVO 1 =====
      case BTN_1:
        moverServo1(-passo);
        break;

      case BTN_2:
        pos1 = 90;
        servo1.write(pos1);
        Serial.println("Servo 1 centralizado");
        break;

      case BTN_3:
        moverServo1(passo);
        break;

      // ===== SERVO 2 =====
      case BTN_4:
        moverServo2(-passo);
        break;

      case BTN_5:
        pos2 = 90;
        servo2.write(pos2);
        Serial.println("Servo 2 centralizado");
        break;

      case BTN_6:
        moverServo2(passo);
        break;

      // ===== SERVO 3 =====
      case BTN_7:
        moverServo3(-passo);
        break;

      case BTN_8:
        pos3 = 90;
        servo3.write(pos3);
        Serial.println("Servo 3 centralizado");
        break;

      case BTN_9:
        moverServo3(passo);
        break;

      // ===== MOTOR =====
      case BTN_UP:
        digitalWrite(MOTOR_PIN, HIGH);
        Serial.println("Motor/Vacuo LIGADO");
        break;

      case BTN_DOWN:
        digitalWrite(MOTOR_PIN, LOW);
        Serial.println("Motor/Vacuo DESLIGADO");
        break;

      default:
        Serial.println("Botao sem funcao.");
        break;
    }

    irrecv.resume();
  }
}