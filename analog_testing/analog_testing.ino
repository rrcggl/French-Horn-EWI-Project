void setup(){                
  Serial.begin(38400);
}

int val;

void loop()                     
{
  val = analogRead(A8);
  Serial.print("analog A8 is: ");
  Serial.println(val);
  delay(2);
}