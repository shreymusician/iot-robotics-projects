#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define BUZZ_PIN 23

// fire sensor pins
const int d[5] = {18, 5, 17, 16, 4};

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool lastFireState = false;
int lastDir[5] = {0,0,0,0,0};

void setup()
{
  Serial.begin(9600);

  pinMode(BUZZ_PIN, OUTPUT);
  digitalWrite(BUZZ_PIN, HIGH);

  for(int i=0;i<5;i++)
  {
    pinMode(d[i], INPUT);
  }

  Wire.begin(21,22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("All clear :)");
}

void loop()
{
  int arr[5];

  for(int i=0;i<5;i++)
  {
    arr[i] = digitalRead(d[i]);
  }

  for(int i=0;i<5;i++)
  {
    Serial.print(arr[i]);
  }
  Serial.println();

  firemsg(arr);
  firedir(arr);

  if(lastFireState)
  {
    buzzerPattern();
  }
}

// ---------- FIRE MESSAGE ----------
void firemsg(int *arr)
{
  bool isfire = false;

  for(int i=0;i<5;i++)
  {
    if(arr[i] == HIGH)
    {
      isfire = true;
      break;
    }
  }

  if(isfire != lastFireState)
  {
    lcd.clear();
    lcd.setCursor(0,0);

    if(isfire)
    {
      lcd.print("Fire Detected !!!");
    }
    else
    {
      lcd.print("All clear :)");
      digitalWrite(BUZZ_PIN, HIGH);
    }

    lastFireState = isfire;
  }
}

// ---------- FIRE DIRECTION ----------
void firedir(int *arr)
{
  int pos[5] = {1,4,7,9,12};
  const char* label[5] = {"L2","L1","C","R1","R2"};

  bool changed = false;

  for(int i=0;i<5;i++)
  {
    if(arr[i] != lastDir[i])
    {
      changed = true;
      break;
    }
  }

  if(changed)
  {
    lcd.setCursor(0,1);
    lcd.print("                ");

    for(int i=0;i<5;i++)
    {
      if(arr[i] == HIGH)
      {
        lcd.setCursor(pos[i],1);
        lcd.print(label[i]);
      }

      lastDir[i] = arr[i];
    }
  }
}

// ---------- BUZZER PATTERN ----------
void buzzerPattern()
{
  digitalWrite(BUZZ_PIN, HIGH);
  delay(50);

  digitalWrite(BUZZ_PIN, LOW);
  delay(50);

  digitalWrite(BUZZ_PIN, HIGH);
  delay(50);

  digitalWrite(BUZZ_PIN, LOW);
  delay(400);
}

