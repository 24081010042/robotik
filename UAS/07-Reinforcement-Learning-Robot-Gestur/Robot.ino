//**************************************
// ROBOT BELA NEGARA BNU GEN 2
// Versi diperbaiki: jalan di Arduino ESP32 core 2.x DAN 3.x
// Perintah serial (115200): 1=maju 2=kiri 3=kanan 4=mundur 5=stop lalu kiri 0=stop
//**************************************

char myData = 0;

// Motor Kiri
int motor1Pin1 = 22;
int motor1Pin2 = 23;
int enable1Pin = 21;

// Motor Kanan
int motor2Pin1 = 17;
int motor2Pin2 = 18;
int enable2Pin = 16;

// Setting PWM properties
const int freq = 30000;
const int pwmChannel = 0;
const int resolution = 8;
const int dutyCycle = 215;

// Tulis kecepatan ke kedua pin enable (cocok untuk core 2.x dan 3.x)
void setSpeed(int duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(enable1Pin, duty);
  ledcWrite(enable2Pin, duty);
#else
  ledcWrite(pwmChannel, duty);
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(enable1Pin, freq, resolution);
  ledcAttach(enable2Pin, freq, resolution);
#else
  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(enable1Pin, pwmChannel);
  ledcAttachPin(enable2Pin, pwmChannel);
#endif
  setSpeed(dutyCycle);
  Serial.println("Robot siap menerima perintah.");
}

void loop() {
  if (Serial.available() > 0) {
    myData = Serial.read();
    switch (myData) {
      case '1': // MAJU
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        break;
      case '2': // KIRI
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, HIGH);
        digitalWrite(motor2Pin2, LOW);
        break;
      case '3': // KANAN
        digitalWrite(motor1Pin1, HIGH);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        break;
      case '4': // MUNDUR
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, HIGH);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, HIGH);
        break;
      case '5': // STOP LALU KIRI
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, LOW);
        break;
      case '0': // STOP
        digitalWrite(motor1Pin1, LOW);
        digitalWrite(motor1Pin2, LOW);
        digitalWrite(motor2Pin1, LOW);
        digitalWrite(motor2Pin2, LOW);
        break;
    }
  }
}
