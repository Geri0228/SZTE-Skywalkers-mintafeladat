
const int ledPin =  2;
const int buttonPin = 3;

int ledState = LOW;
unsigned long previousMillis = 0;
const long interval = 500;
int buttonState = 0;
int lastButtonState = 0;
unsigned long buttonPressStart = 0;
unsigned long buttonPressTime = 0;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT);
}

void blink(){
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval){
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
  }
}

enum Mode {BLINK, CONTINUOUS, OFF};
Mode mode = BLINK;

void loop() {
   switch (mode) {
    case BLINK:
      blink();
      break;
    case CONTINUOUS:
      digitalWrite(ledPin, HIGH);
      break;
    case OFF:
      digitalWrite(ledPin, LOW);
      break;
  }
  
  buttonState = digitalRead(buttonPin);
  
  if (buttonState == HIGH && lastButtonState == LOW){
    buttonPressStart=millis();
  }
  if (buttonState==LOW && lastButtonState==HIGH){
    buttonPressTime=millis()-buttonPressStart;
    
    if(buttonPressTime>=500){
      mode=CONTINUOUS;
    }
    else{
      if(mode==BLINK){
        mode=OFF;
      }
      else if(mode==CONTINUOUS){
        mode=BLINK;
      }
      else{
        mode=BLINK;
      }
   }
 }
  lastButtonState=buttonState;
}
