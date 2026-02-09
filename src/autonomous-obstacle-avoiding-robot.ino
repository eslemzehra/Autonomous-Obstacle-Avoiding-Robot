/*
 Project Title : Autonomous Obstacle Avoiding Robot
 Description   : An Arduino-based autonomous robot that detects obstacles
                 using an ultrasonic sensor and avoids them by changing
                 direction automatically.
                 
 Hardware      : Arduino Mega 2560
                 HC-SR04 Ultrasonic Sensor
                 L298N Motor Driver
                 DC Motors

 Functionality :
 - Moves forward when the path is clear
 - Stops when an obstacle is detected
 - Waits for 1 second
 - Randomly turns left or right
 - Continues movement

 Author        : Eslem Zehra Eski
 Language      : Arduino C / C++
*/

#define trigPin 9
#define echoPin 10

#define in1 2
#define in2 3
#define in3 4
#define in4 5

#define GUVENLI_MESAFE 20

long sure;
int mesafe;

unsigned long zamanBaslangic = 0;
bool beklemeMod = false;
bool donusMod = false;
int donusYonu = 0;
unsigned long donusSuresi = 500;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  Serial.begin(9600);
  randomSeed(analogRead(A0));

  delay(1000);
}

void loop() {
  unsigned long simdi = millis();
  mesafe = mesafeOlc();

  Serial.print("Mesafe: ");
  Serial.println(mesafe);

  if (!beklemeMod && !donusMod) {
    if (mesafe > GUVENLI_MESAFE) {
      ileriGit();
    } else {
      dur();
      beklemeMod = true;
      zamanBaslangic = simdi;
    }
  }

  if (beklemeMod) {
    dur();
    if (simdi - zamanBaslangic >= 800) {
      beklemeMod = false;
      donusMod = true;
      donusYonu = random(0, 2);

      // Engel ne kadar yakınsa o kadar uzun dön
      donusSuresi = map(mesafe, 5, GUVENLI_MESAFE, 800, 400);
      donusSuresi = constrain(donusSuresi, 400, 800);

      zamanBaslangic = simdi;
    }
  }

  if (donusMod) {
    (donusYonu == 0) ? sagaDon() : solaDon();

    if (simdi - zamanBaslangic >= donusSuresi) {
      donusMod = false;
      dur();
    }
  }
}

// ---------- FONKSİYONLAR ----------
int mesafeOlc() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  sure = pulseIn(echoPin, HIGH, 25000); // timeout
  if (sure == 0) return 999;

  return sure * 0.034 / 2;
}

void ileriGit() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void dur() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void sagaDon() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void solaDon() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}
