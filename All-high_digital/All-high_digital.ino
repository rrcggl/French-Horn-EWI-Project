void setup() {
  // put your setup code here, to run once:
  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);

  digitalWrite(LED_BUILTIN, HIGH);
}

void loop(){

  digitalWriteFast(16, 1);
  digitalWriteFast(15, 1);
  digitalWriteFast(14, 1);

}