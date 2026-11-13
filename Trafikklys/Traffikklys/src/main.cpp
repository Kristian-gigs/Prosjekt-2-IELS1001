#include <Arduino.h> //inkluderer Arduino biblioteket
#include <Servo.h> //inkluderer servo bibilotek
#include <Button.h> //inkluderer  et bibliotek for bruk av knapper.
Servo myservo; //lager en servo object for å styre servoen. kan ha optil 12 servoer på et brett
int pos = 0; //setter posisjon til = 0
Button button(2);//setter opp en knapp på pin 2
bool button_on = false; //setter opp en boolsk variabel for å holde styr på om knappen er trykket eller ikke
bool hold_button = false;// setter opp en boolsk variabel for å holde styr på om knappen er holdt nede eller ikke
uint32_t last_report =0; // setter opp en variabel for å holde styr på siste rapporteringstid

void setup() {
button.begin(); //starter knappfunksjonen
myservo.attach(9); //setter servoen på pin 9
while (!Serial){
};
Serial.begin(115200); // starter seriell kommunikasjon med 115200 baud rate

}

void loop() {  
if (button.pressed_for(500)) // hvis knappen har vært trykket i 500 ms
{
  if (!hold_button){
  button_on=!button_on;
    myservo.write(button_on ? 0:85)
    //myservo.write
    Serial.println(button_on ? "Button on" : "Button off");//printer ut om knappen er på eller av
    hold_button = true;
  }//hvis knappen har vært trukket i 500 ms og hold_button er false, så endres button_on til det motsatte av det den var, så i dette tilfølget blir det posisjon 0 og posisjon 90 på servoen 
}
else 
{
    hold_button = false;
}

uint32_t held = button.held_time();
if (held > 0 && (uint32_t)(millis()-last_report)>= 500)
{
  last_report=millis();
  Serial.println("held for ");
  Serial.print(held);
	Serial.println(" ms");
}//printer ut hvor lenge knappen har vært holdt nede
}
