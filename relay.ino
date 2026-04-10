int IR=13;
int RELAY=12;
int value;
int count;
void setup() {
  pinMode(IR,INPUT);
  pinMode(RELAY,OUTPUT);
  Serial.begin(9600);

  // put your setup code here, to run once:

}

void loop() {
  value=digitalRead(IR);
  if(value==LOW){
    count++;
    if(count%2==1){
      digitalWrite(RELAY,HIGH);
      Serial.println("LIGHT ON");
      delay(500);
    }
    else{
      digitalWrite(RELAY,LOW);
      Serial.println("LIGHT OFF");
    }
    delay(500);
  }
  // put your main code here, to run repeatedly:

}
