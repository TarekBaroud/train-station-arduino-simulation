#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// ===================== STATION PINS =====================

int led_station_1 = 23;
int led_station_2 = 22;
int led_station_3 = 24;
int led_station_4 = 25;
int led_station_5 = 26;
int led_station_6 = 27;
int led_station_7 = 28;
int led_station_8 = 29;
int led_station_9 = 32;
int led_station_10 = 30;
int led_station_11 = 33;
int led_station_12 = 31;

int station_red = 36;
int station_yellow = 35;
int station_green = 34;
int siren = 37;
int gate = 7;

int unit = 400;

// Danger traffic light
int danger_green = 49;
int danger_red = 50;
int danger_yellow = 51;

// Yellow after resume
int resume_yellow_time = 6000;

Servo servo;
LiquidCrystal_I2C lcd(0x27, 20, 4);

bool doorIsOpen = false;

// ===================== STATION MAP =====================

int stationPins[13] = {
  0,
  23,  // 1 KYEM
  22,  // 2 ANNA
  24,  // 3 SOUR
  25,  // 4 NAKOURA
  26,  // 5 SAYDA
  27,  // 6 JEYE
  28,  // 7 DAMOUR
  29,  // 8 KHALDE
  32,  // 9 LAKLOUK
  30,  // 10 BAYROUTH
  33,  // 11 AHDEN
  31   // 12 JOUNIEH
};

String stationNames[13] = {
  "",
  "KYEM",
  "ANNA",
  "SOUR",
  "NAKOURA",
  "SAYDA",
  "JEYE",
  "DAMOUR",
  "KHALDE",
  "LAKLOUK",
  "BAYROUTH",
  "AHDEN",
  "JOUNIEH"
};

// ===================== KEYPAD 10 PINS =====================
// Keypad left to right:
// pin 1  -> Arduino 39
// pin 2  -> Arduino 40
// pin 3  -> Arduino 41
// pin 4  -> Arduino 42
// pin 5  -> Arduino 43
// pin 6  -> Arduino 44
// pin 7  -> Arduino 45
// pin 8  -> Arduino 46
// pin 9  -> Arduino 47
// pin 10 -> Arduino 48

const byte KEYPAD_LINES = 10;

byte keypadLines[KEYPAD_LINES] = {
  39, 40, 41, 42, 43, 44, 45, 46, 47, 48
};

// We use 1, 2, 3, 4, 5, A, B, C
const byte CONTROL_KEYS_COUNT = 8;

char controlKeys[CONTROL_KEYS_COUNT] = {
  '1', '2', '3', '4', '5', 'A', 'B', 'C'
};

byte keyLineA[CONTROL_KEYS_COUNT];
byte keyLineB[CONTROL_KEYS_COUNT];

// ===================== ROUTES =====================

const int route_start[] = {
  1, 2, 5
};

const int route_ensemble_1[] = {
  5, 2, 1, 2, 5
};

const int route_ensemble_2[] = {
  5, 3, 4, 3, 5
};

const int route_to_khalde[] = {
  5, 6, 7, 8
};

const int route_back_to_sayda[] = {
  8, 7, 6, 5
};

const int route_ensemble_4[] = {
  8, 10, 12, 10, 8
};

const int route_ensemble_5[] = {
  8, 9, 11, 9, 8
};

int currentDecisionStation = 5;
bool firstStartDone = false;

// ===================== DOOR FUNCTIONS =====================

void openDoor()
{
  servo.write(90);
  doorIsOpen = true;
}

void closeDoor()
{
  servo.write(0);
  doorIsOpen = false;
}

// ===================== KEYPAD FUNCTIONS =====================

void setAllKeypadInput()
{
  for (byte i = 0; i < KEYPAD_LINES; i++)
  {
    pinMode(keypadLines[i], INPUT_PULLUP);
  }
}

bool scanPairRaw(byte &a, byte &b)
{
  for (byte outPin = 0; outPin < KEYPAD_LINES; outPin++)
  {
    setAllKeypadInput();

    pinMode(keypadLines[outPin], OUTPUT);
    digitalWrite(keypadLines[outPin], LOW);

    delayMicroseconds(100);

    for (byte inPin = 0; inPin < KEYPAD_LINES; inPin++)
    {
      if (inPin != outPin)
      {
        if (digitalRead(keypadLines[inPin]) == LOW)
        {
          if (outPin < inPin)
          {
            a = outPin;
            b = inPin;
          }
          else
          {
            a = inPin;
            b = outPin;
          }

          setAllKeypadInput();
          return true;
        }
      }
    }
  }

  setAllKeypadInput();
  return false;
}

bool scanPairStable(byte &a, byte &b)
{
  byte a1, b1;
  byte a2, b2;

  if (!scanPairRaw(a1, b1))
  {
    return false;
  }

  delay(40);

  if (!scanPairRaw(a2, b2))
  {
    return false;
  }

  if (a1 == a2 && b1 == b2)
  {
    a = a1;
    b = b1;
    return true;
  }

  return false;
}

bool anyKeyPressed()
{
  byte a, b;
  return scanPairRaw(a, b);
}

void waitKeyRelease()
{
  while (anyKeyPressed())
  {
    delay(20);
  }

  delay(120);
}

void waitForKeyPair(byte &a, byte &b)
{
  while (!scanPairStable(a, b))
  {
    delay(20);
  }

  waitKeyRelease();
}

char getKeypadKey()
{
  byte a, b;

  if (!scanPairStable(a, b))
  {
    return 0;
  }

  waitKeyRelease();

  for (byte i = 0; i < CONTROL_KEYS_COUNT; i++)
  {
    if (keyLineA[i] == a && keyLineB[i] == b)
    {
      return controlKeys[i];
    }
  }

  return '?';
}

void calibrateKeypad()
{
  setAllKeypadInput();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Keypad setup");
  lcd.setCursor(0, 1);
  lcd.print("Press asked keys");
  lcd.setCursor(0, 2);
  lcd.print("1 2 3 4 5 A B C");
  delay(1800);

  waitKeyRelease();

  for (byte i = 0; i < CONTROL_KEYS_COUNT; i++)
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Keypad setup");

    lcd.setCursor(0, 1);
    lcd.print("Press key:");

    lcd.setCursor(11, 1);
    lcd.print(controlKeys[i]);

    lcd.setCursor(0, 2);
    lcd.print("Then release it");

    waitForKeyPair(keyLineA[i], keyLineB[i]);

    lcd.setCursor(0, 3);
    lcd.print("Saved");
    delay(700);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Keypad ready");
  delay(1000);
}

// ===================== DANGER TRAFFIC FUNCTIONS =====================

void dangerTrafficOff()
{
  digitalWrite(danger_green, LOW);
  digitalWrite(danger_yellow, LOW);
  digitalWrite(danger_red, LOW);
}

void dangerTrafficGreen()
{
  digitalWrite(danger_green, HIGH);
  digitalWrite(danger_yellow, LOW);
  digitalWrite(danger_red, LOW);
}

void dangerTrafficYellow()
{
  digitalWrite(danger_green, LOW);
  digitalWrite(danger_yellow, HIGH);
  digitalWrite(danger_red, LOW);
}

void dangerTrafficRed()
{
  digitalWrite(danger_green, LOW);
  digitalWrite(danger_yellow, LOW);
  digitalWrite(danger_red, HIGH);
}

void showEmergencyScreen()
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EMERGENCY STOP");

  lcd.setCursor(0, 1);

  if (doorIsOpen)
  {
    lcd.print("Door: OPEN");
  }
  else
  {
    lcd.print("Door: CLOSED");
  }

  lcd.setCursor(0, 2);
  lcd.print("C Open/Close door");

  lcd.setCursor(0, 3);
  lcd.print("B Resume");
}

void emergencyStop()
{
  int oldRed = digitalRead(station_red);
  int oldYellow = digitalRead(station_yellow);
  int oldGreen = digitalRead(station_green);
  int oldSiren = digitalRead(siren);

  digitalWrite(siren, LOW);
  dangerTrafficRed();

  showEmergencyScreen();

  while (true)
  {
    char key = getKeypadKey();

    if (key == 'C')
    {
      if (doorIsOpen)
      {
        closeDoor();
      }
      else
      {
        openDoor();
      }

      showEmergencyScreen();
    }

    if (key == 'B')
    {
      break;
    }

    delay(20);
  }

  // Safety: always close door before moving again
  closeDoor();
  delay(500);

  dangerTrafficOff();
  delay(100);

  dangerTrafficYellow();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RESUME MODE");

  lcd.setCursor(0, 1);
  lcd.print("Danger: YELLOW");

  lcd.setCursor(0, 2);
  lcd.print("Door is closed");

  lcd.setCursor(0, 3);
  lcd.print("6 seconds...");

  delay(resume_yellow_time);

  dangerTrafficOff();
  delay(100);

  dangerTrafficGreen();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Danger: GREEN");

  lcd.setCursor(0, 1);
  lcd.print("Train continues");

  delay(1000);

  digitalWrite(station_red, oldRed);
  digitalWrite(station_yellow, oldYellow);
  digitalWrite(station_green, oldGreen);
  digitalWrite(siren, oldSiren);

  lcd.clear();
}

// ===================== WAIT FUNCTION WITH DANGER =====================

void waitWithDanger(unsigned long ms)
{
  unsigned long elapsed = 0;
  unsigned long lastTime = millis();

  while (elapsed < ms)
  {
    char key = getKeypadKey();

    if (key == 'A')
    {
      emergencyStop();
      lastTime = millis();
    }

    unsigned long currentTime = millis();
    elapsed += currentTime - lastTime;
    lastTime = currentTime;

    delay(5);
  }
}

// ===================== BASIC FUNCTIONS =====================

void allStationLightsOff()
{
  for (int i = 1; i <= 12; i++)
  {
    digitalWrite(stationPins[i], LOW);
  }
}

void setTrafficRed()
{
  digitalWrite(station_red, HIGH);
  digitalWrite(station_yellow, LOW);
  digitalWrite(station_green, LOW);
  digitalWrite(siren, LOW);
  closeDoor();
}

void showCurrentNext(int currentStation, int nextStation, bool hasNext)
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Current station:");

  lcd.setCursor(0, 1);
  lcd.print(stationNames[currentStation]);

  if (hasNext)
  {
    lcd.setCursor(0, 2);
    lcd.print("Next station:");

    lcd.setCursor(0, 3);
    lcd.print(stationNames[nextStation]);
  }
}

void stationStopCycle()
{
  digitalWrite(station_red, LOW);
  digitalWrite(station_yellow, HIGH);
  digitalWrite(station_green, LOW);
  digitalWrite(siren, HIGH);

  waitWithDanger(unit);

  digitalWrite(station_yellow, LOW);
  digitalWrite(siren, LOW);
  digitalWrite(station_green, HIGH);
  openDoor();

  waitWithDanger(2 * unit);

  digitalWrite(station_green, LOW);
  digitalWrite(station_yellow, HIGH);
  digitalWrite(siren, HIGH);

  waitWithDanger(unit);

  digitalWrite(station_yellow, LOW);
  digitalWrite(siren, LOW);
  digitalWrite(station_red, HIGH);
  closeDoor();
}

void moveToNextStation(int currentStation, int nextStation)
{
  digitalWrite(stationPins[nextStation], LOW);

  for (int j = 0; j < 2; j++)
  {
    digitalWrite(stationPins[currentStation], HIGH);

    digitalWrite(stationPins[nextStation], HIGH);
    waitWithDanger(500);

    digitalWrite(stationPins[nextStation], LOW);
    waitWithDanger(500);
  }

  digitalWrite(stationPins[currentStation], LOW);
  digitalWrite(stationPins[nextStation], HIGH);
}

void runRoute(const int route[], int routeSize, bool skipFirstStationStop)
{
  if (routeSize <= 0)
  {
    return;
  }

  setTrafficRed();
  dangerTrafficGreen();

  for (int i = 0; i < routeSize; i++)
  {
    digitalWrite(stationPins[route[i]], HIGH);
    waitWithDanger(15);
  }

  waitWithDanger(3000);

  for (int i = 0; i < routeSize; i++)
  {
    digitalWrite(stationPins[route[i]], LOW);
    waitWithDanger(15);
  }

  digitalWrite(stationPins[route[0]], HIGH);

  for (int i = 0; i < routeSize; i++)
  {
    int currentStation = route[i];

    bool hasNext = false;
    int nextStation = 0;

    if (i < routeSize - 1)
    {
      hasNext = true;
      nextStation = route[i + 1];
    }

    showCurrentNext(currentStation, nextStation, hasNext);

    digitalWrite(stationPins[currentStation], HIGH);

    if (!(skipFirstStationStop && i == 0))
    {
      stationStopCycle();
    }

    if (hasNext)
    {
      moveToNextStation(currentStation, nextStation);
    }
  }

  setTrafficRed();
  dangerTrafficGreen();
}

// ===================== LCD MENUS =====================

void showSaydaMenu()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("At SAYDA choose:");

  lcd.setCursor(0, 1);
  lcd.print("1 South-West Leb.");

  lcd.setCursor(0, 2);
  lcd.print("2 South-East Leb.");

  lcd.setCursor(0, 3);
  lcd.print("3 To KHALDE");
}

void showKhaldeMenu()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("At KHALDE choose:");

  lcd.setCursor(0, 1);
  lcd.print("3 Back to SAYDA");

  lcd.setCursor(0, 2);
  lcd.print("4 North-West Leb.");

  lcd.setCursor(0, 3);
  lcd.print("5 North-East Leb.");
}

char waitForChoiceAtSayda()
{
  showSaydaMenu();

  while (true)
  {
    char key = getKeypadKey();

    if (key == 'A')
    {
      emergencyStop();
      showSaydaMenu();
    }

    if (key == '1' || key == '2' || key == '3')
    {
      return key;
    }

    if (key == '4' || key == '5' || key == '?' || key == 'C' || key == 'B')
    {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("From SAYDA use:");
      lcd.setCursor(0, 1);
      lcd.print("1 or 2 or 3");
      delay(1200);
      showSaydaMenu();
    }

    delay(30);
  }
}

char waitForChoiceAtKhalde()
{
  showKhaldeMenu();

  while (true)
  {
    char key = getKeypadKey();

    if (key == 'A')
    {
      emergencyStop();
      showKhaldeMenu();
    }

    if (key == '3' || key == '4' || key == '5')
    {
      return key;
    }

    if (key == '1' || key == '2' || key == '?' || key == 'C' || key == 'B')
    {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("From KHALDE use:");
      lcd.setCursor(0, 1);
      lcd.print("3 or 4 or 5");
      delay(1200);
      showKhaldeMenu();
    }

    delay(30);
  }
}

// ===================== SETUP =====================

void setup()
{
  Serial.begin(9600);

  pinMode(led_station_1, OUTPUT);
  pinMode(led_station_2, OUTPUT);
  pinMode(led_station_3, OUTPUT);
  pinMode(led_station_4, OUTPUT);
  pinMode(led_station_5, OUTPUT);
  pinMode(led_station_6, OUTPUT);
  pinMode(led_station_7, OUTPUT);
  pinMode(led_station_8, OUTPUT);
  pinMode(led_station_9, OUTPUT);
  pinMode(led_station_10, OUTPUT);
  pinMode(led_station_11, OUTPUT);
  pinMode(led_station_12, OUTPUT);

  pinMode(station_red, OUTPUT);
  pinMode(station_yellow, OUTPUT);
  pinMode(station_green, OUTPUT);
  pinMode(siren, OUTPUT);

  pinMode(danger_green, OUTPUT);
  pinMode(danger_yellow, OUTPUT);
  pinMode(danger_red, OUTPUT);

  servo.attach(gate);
  closeDoor();

  lcd.init();
  lcd.backlight();
  lcd.clear();

  allStationLightsOff();
  setTrafficRed();
  dangerTrafficGreen();

  calibrateKeypad();
}

// ===================== LOOP =====================

void loop()
{
  if (!firstStartDone)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Starting system");
    lcd.setCursor(0, 1);
    lcd.print("KYEM to SAYDA");
    waitWithDanger(1000);

    runRoute(route_start, 3, false);

    currentDecisionStation = 5;
    firstStartDone = true;
  }

  if (currentDecisionStation == 5)
  {
    char choice = waitForChoiceAtSayda();

    if (choice == '1')
    {
      runRoute(route_ensemble_1, 5, true);
      currentDecisionStation = 5;
    }
    else if (choice == '2')
    {
      runRoute(route_ensemble_2, 5, true);
      currentDecisionStation = 5;
    }
    else if (choice == '3')
    {
      runRoute(route_to_khalde, 4, true);
      currentDecisionStation = 8;
    }
  }

  else if (currentDecisionStation == 8)
  {
    char choice = waitForChoiceAtKhalde();

    if (choice == '3')
    {
      runRoute(route_back_to_sayda, 4, true);
      currentDecisionStation = 5;
    }
    else if (choice == '4')
    {
      runRoute(route_ensemble_4, 5, true);
      currentDecisionStation = 8;
    }
    else if (choice == '5')
    {
      runRoute(route_ensemble_5, 5, true);
      currentDecisionStation = 8;
    }
  }
}
