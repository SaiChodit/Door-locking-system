#include <Keypad.h>
#include <Servo.h>

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8,9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
Servo lockServo;

String password = "1234";
String input = "";

void setup() {
  lockServo.attach(10);
  lockServo.write(0); // Locked
  pinMode(11, OUTPUT); // Buzzer
  Serial.begin(9600);
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      if (input == password) {
        unlock();
      } else {
        alert();
      }
      input = "";
    } else {
      input += key;
    }
  }
}

void unlock() {
  Serial.println("Access Granted");
  lockServo.write(90); // Unlock
  delay(5000);
  lockServo.write(0); // Lock again
}

void alert() {
  Serial.println("Wrong Password");
  digitalWrite(11, HIGH);
  delay(1000);
  digitalWrite(11, LOW);
}
