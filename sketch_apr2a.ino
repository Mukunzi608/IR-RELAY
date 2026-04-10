int ldrpin=12;
int ledpin=13;
void setup() {
  pinMode(ledpin,OUTPUT);
  Serial.begin(9600);
  // put your setup code here, to run once:

}

void loop() {
  int ldrvalue= analogRead(ldrpin);
  if(ldrvalue<100){
    digitalWrite(ledpin,HIGH);
    Serial.print("Burije:\n");
    Serial.print(ldrvalue);
  }
  else{
    digitalWrite(ledpin,LOW);
    Serial.print("Burakeye:\n");
    Serial.print(ldrvalue);
  }
  delay(500);
  // put your main code here, to run repeatedly:

}
