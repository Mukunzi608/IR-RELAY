int yellow=13;
int blue=12;
int red=11;
int buzzer=7;
void setup() {
  pinMode(yellow,OUTPUT);
  pinMode(blue,OUTPUT);
  pinMode(red,OUTPUT);
  pinMode(buzzer,OUTPUT);
  Serial.begin(9600);
  // put your setup code here, to run once:

}

void loop() {
  digitalWrite(red,LOW);
  digitalWrite(yellow,LOW);
  digitalWrite(buzzer,LOW);
  digitalWrite(blue,LOW);
  delay(500);
  digitalWrite(yellow,HIGH);
  delay(500);
  digitalWrite(yellow,LOW);
  delay(500);
  digitalWrite(red,HIGH);
  if(red ==HIGH){
digitalWrite(buzzer,HIGH);
  }
  else{
    digitalWrite(buzzer,LOW);
  }
  
  delay(500);
  digitalWrite(red,LOW);
  digitalWrite(buzzer,LOW);
  delay(500);
  digitalWrite(blue,HIGH);
  delay(500);
  digitalWrite(blue,LOW);
  delay(500);
  // put your main code here, to run repeatedly:

}
