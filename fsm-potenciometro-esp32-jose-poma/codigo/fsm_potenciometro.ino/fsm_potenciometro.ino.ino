const int pinPot = 34;
const int pinLED = 2;
const int pinBoton = 15;

volatile int estado = 0;

hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

volatile bool flagTimer = false;
volatile int contadorParpadeos = 0;
volatile bool estadoLED = false;

bool ultimoBoton = HIGH;

void IRAM_ATTR onTimer() {
  portENTER_CRITICAL_ISR(&timerMux);
  flagTimer = true;
  portEXIT_CRITICAL_ISR(&timerMux);
}

void setup() {
  pinMode(pinLED, OUTPUT);
  pinMode(pinBoton, INPUT_PULLUP);

  ledcSetup(0, 5000, 8);
  ledcAttachPin(pinLED, 0);

  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 1000000, true);
  timerAlarmEnable(timer);
}

void loop() {

  bool lectura = digitalRead(pinBoton);

  if (ultimoBoton == HIGH && lectura == LOW) {
    estado++;
    if (estado > 2) estado = 0;

    if (estado == 2) {
      contadorParpadeos = 0;
      estadoLED = false;
    }
  }

  ultimoBoton = lectura;

  switch (estado) {

    case 0:
      ledcWrite(0, 0);
      break;

    case 1: {
      int valorADC = analogRead(pinPot);
      int pwm = map(valorADC, 0, 4095, 0, 255);
      ledcWrite(0, pwm);
      break;
    }

    case 2:

      if (flagTimer) {
        portENTER_CRITICAL(&timerMux);
        flagTimer = false;
        portEXIT_CRITICAL(&timerMux);

        estadoLED = !estadoLED;
        ledcWrite(0, estadoLED ? 255 : 0);

        if (!estadoLED) {
          contadorParpadeos++;
        }

        if (contadorParpadeos >= 5) {
          estado = 0;
          ledcWrite(0, 0);
        }
      }

      break;
  }
}