// TRIAJE ELECTRONICO (version simple) - Arduino Uno
// Botones: SUBIR (A0), BAJAR (A1), OK / Nuevo paciente (A2)  -> cada uno a GND

#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);   // RS, E, D4, D5, D6, D7

const int LED_VERDE = 8;
const int LED_AMARILLO = 9;
const int LED_ROJO = 10;
const int BTN_SUBIR = A0;
const int BTN_BAJAR = A1;
const int BTN_OK = A2;

// Arreglos de pacientes (nivel: 0 = verde, 1 = amarillo, 2 = rojo)
const int MAX = 10;
int registro[MAX];
int fc[MAX];
int spo2[MAX];
int temp[MAX];       // en decimas: 365 = 36.5 C
int nivel[MAX];
int totalRegistrados = 0;
int pagina = 0;      // 0 = inicio, 1..n = pacientes, n+1 = resumen


// ---------- Funciones de apoyo ----------

int cantidad() {                         // pacientes guardados (maximo MAX)
  if (totalRegistrados < MAX) return totalRegistrados;
  return MAX;
}

void apagarLeds() {
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_ROJO, LOW);
}

void encenderLed(int n) {
  apagarLeds();
  if (n == 0) digitalWrite(LED_VERDE, HIGH);
  if (n == 1) digitalWrite(LED_AMARILLO, HIGH);
  if (n == 2) digitalWrite(LED_ROJO, HIGH);
}

const char* nombre(int n) {
  if (n == 0) return "VERDE";
  if (n == 1) return "AMARILLO";
  return "ROJO";
}

void esperarOK() {                       // espera a que se presione y suelte OK
  while (digitalRead(BTN_OK) == HIGH) { }
  delay(50);
  while (digitalRead(BTN_OK) == LOW) { }
  delay(50);
}

// ---------- Clasificacion ----------

int clasificar(int f, int s, int t) {
  // ROJO si algun valor esta en rango severo
  if (f < 50 || f > 120 || s < 90 || t < 350 || t >= 390) return 2;
  // AMARILLO si algun valor esta en rango moderado
  if (f < 60 || f > 100 || s < 95 || t < 360 || t >= 380) return 1;
  // VERDE si todo es normal
  return 0;
}

// ---------- Nuevo paciente ----------

void nuevoPaciente() {
  apagarLeds();

  // 1) FC y SpO2 aleatorias
  int f = random(40, 141);
  int s = random(80, 101);
  lcd.clear();
  lcd.print("FC:");
  lcd.print(f);
  lcd.print(" SpO2:");
  lcd.print(s);
  lcd.print("%");
  lcd.setCursor(0, 1);
  lcd.print("OK: ingresar T");
  esperarOK();

  // 2) Temperatura con los pulsadores (mantener presionado para avanzar rapido)
  int t = 365;
  lcd.clear();
  lcd.setCursor(0, 1);
  lcd.print("+/-  OK:Confirma");
  while (digitalRead(BTN_OK) == HIGH) {
    if (digitalRead(BTN_SUBIR) == LOW && t < 420) t++;
    if (digitalRead(BTN_BAJAR) == LOW && t > 340) t--;
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(t / 10);
    lcd.print(".");
    lcd.print(t % 10);
    lcd.print(" C");
    delay(150);
  }
  while (digitalRead(BTN_OK) == LOW) { }   // esperar a que suelte OK
  delay(50);

  // 3) Clasificar y guardar
  int n = clasificar(f, s, t);
  int pos = totalRegistrados % MAX;        // si se llena, sobreescribe el mas antiguo
  totalRegistrados++;
  registro[pos] = totalRegistrados;
  fc[pos] = f;
  spo2[pos] = s;
  temp[pos] = t;
  nivel[pos] = n;

  // 4) Mostrar resultado
  encenderLed(n);
  lcd.clear();
  lcd.print("#");
  lcd.print(totalRegistrados);
  lcd.print(" Prio: ");
  if (n == 0) lcd.print("BAJA");
  if (n == 1) lcd.print("MEDIA");
  if (n == 2) lcd.print("ALTA");
  lcd.setCursor(0, 1);
  if (n == 0) lcd.print("Atencion Normal");
  if (n == 1) lcd.print("Observacion");
  if (n == 2) lcd.print("Atencion Urgente");
  esperarOK();
}

// ---------- Consulta de pacientes ----------

void mostrarPagina() {
  int n = cantidad();
  lcd.clear();

  if (pagina == 0) {                       // inicio
    lcd.print("Pacientes: ");
    lcd.print(n);
    lcd.setCursor(0, 1);
    lcd.print("OK:Nuevo +/-:Ver");
    apagarLeds();

  } else if (pagina <= n) {                // un paciente
    int i = pagina - 1;
    lcd.print("#");
    lcd.print(registro[i]);
    lcd.print(" FC:");
    lcd.print(fc[i]);
    lcd.print(" O:");
    lcd.print(spo2[i]);
    lcd.setCursor(0, 1);
    lcd.print("T:");
    lcd.print(temp[i] / 10);
    lcd.print(".");
    lcd.print(temp[i] % 10);
    lcd.print(" ");
    lcd.print(nombre(nivel[i]));
    encenderLed(nivel[i]);

  } else {                                 // resumen por categoria
    int verde = 0, amarillo = 0, rojo = 0;
    for (int i = 0; i < n; i++) {
      if (nivel[i] == 0) verde++;
      if (nivel[i] == 1) amarillo++;
      if (nivel[i] == 2) rojo++;
    }
    lcd.print("Verde:");
    lcd.print(verde);
    lcd.print(" Amari.:");
    lcd.print(amarillo);
    lcd.setCursor(0, 1);
    lcd.print("Rojo:");
    lcd.print(rojo);
    lcd.print("  Total:");
    lcd.print(n);
    apagarLeds();
  }
}

// ---------- Programa principal ----------

void setup() {
  lcd.begin(16, 2);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BTN_SUBIR, INPUT_PULLUP);
  pinMode(BTN_BAJAR, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  randomSeed(analogRead(A5));              // A5 sin conectar

  lcd.print("TRIAJE");
  lcd.setCursor(0, 1);
  lcd.print("ELECTRONICO");
  delay(1500);
  mostrarPagina();
}

void loop() {
  if (digitalRead(BTN_SUBIR) == LOW) {
    pagina = (pagina + 1) % (cantidad() + 2);
    mostrarPagina();
    delay(250);
  }
  if (digitalRead(BTN_BAJAR) == LOW) {
    pagina = (pagina + cantidad() + 1) % (cantidad() + 2);
    mostrarPagina();
    delay(250);
  }
  if (digitalRead(BTN_OK) == LOW) {
    while (digitalRead(BTN_OK) == LOW) { }   // esperar a que suelte OK
    delay(50);
    nuevoPaciente();
    pagina = 0;
    mostrarPagina();
  }
}
