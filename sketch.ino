int LDRPIN=2;
int LEDPIN=4;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  pinMode(LDRPIN,INPUT);
  pinMode(LEDPIN,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int a=analogRead(LDRPIN);
  Serial.println(a);
  if(a>2000)
  {
    digitalWrite(LEDPIN,LOW);
    Serial.println("LIGHT OFF");
  }
  else{
    digitalWrite(LEDPIN,HIGH);
    Serial.println("LIGHT ON");
  }
  Serial.println((a));
  delay(10); // this speeds up the simulation
}