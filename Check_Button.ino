// Cskkollógomb Ver:1.0.0
// Készítette: Borsos Balázs Elek
// mini pro style on board

int ledvis = 13;  // ledvilágítzás kapcsoló
int ledria0 = 12;  // alarm 0
int ledria1 = 2;  // alarm 0
const int chechkrate = A0; // % állítás
int checkbutt = A1;   // Tcskkoló gomg
int checkcon = A2;   // teszt gomb
int esely = 0;
int chkbt = 0;
int chkco = 0;
int randNumber = 0;
boolean pb = false;

void setup() {
  Serial.begin(9600);
  pinMode(ledvis, OUTPUT);
  pinMode(ledria0, OUTPUT);
  pinMode(ledria1, OUTPUT);
  pinMode(checkbutt, INPUT);
  pinMode(checkcon, INPUT);
  digitalWrite(ledvis, LOW);
  digitalWrite(ledria0, LOW);
  digitalWrite(ledria1, LOW);

}
void loop() {
  esely = analogRead(chechkrate);
  chkbt = digitalRead(checkbutt);
  chkco = digitalRead(checkcon);
  if (chkbt == LOW && pb == true){
    pb = false;
  }
  
  if (chkbt == HIGH && pb == false) {
    pb = true;
    Serial.print("CHEKKOLÁSSS!!!:");
    tone(8, 1000, 100);
    digitalWrite(ledvis, HIGH);
    delay(500);
    if (chkco == HIGH) {
        goto alarm;
    }
    randNumber = random(0, esely);
    Serial.print("randNUM:");
    Serial.println(randNumber);
    if ( randNumber <= 5 ) {
      alarm:
      digitalWrite(ledria0, HIGH);
      tone(8, 1000, 300);
      delay(300);
      digitalWrite(ledria0, LOW);
      digitalWrite(ledria1, HIGH);
      tone(8, 1500, 300);
      delay(300);
      digitalWrite(ledria0, HIGH);
      digitalWrite(ledria1, LOW);
      tone(8, 1000, 300);
      delay(300);
      digitalWrite(ledria0, LOW);
      digitalWrite(ledria1, HIGH);
      delay(300);
      digitalWrite(ledria1, LOW);
      delay(300);
    }
   digitalWrite(ledvis, LOW);
  }
  delay(10);        // delay in between reads for stability
}
