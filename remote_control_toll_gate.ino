#include <Servo.h>
#include <IRremote.hpp>

const int servoPin = 3;
int receiver=4;   

/*-----( Declare objects )-----*/
IRrecv irrecv(receiver);           // create instance of 'irrecv'
decode_results results;            // create instance of 'decode_results'
/*-----( Declare Variables )-----*/
 
 
Servo gateServo;


int currentPos = -1;  // Unknown at start


void setup() {
  Serial.begin(9600);
    irrecv.enableIRIn(); // Start the receiver

  // Move to 0° (closed)
  gateServo.attach(3);    // Reattach
  gateServo.write(0);
  delay(500);             // Wait for the servo to reach position
  gateServo.detach();     // Stop holding (no vibration)
  

}

void loop() {
 
if (irrecv.decode(&results)) // have we received an IR signal?
{
   Serial.println(results.value, HEX);  
  if (results.value==0x807F02FD && currentPos != 90) {
    gateServo.attach(servoPin);
    gateServo.write(90);
    delay(500);         // Allow movement
    gateServo.detach();
    delay(5000);
    currentPos = 90;
  
  } 
  
  else if (results.value==0x807F22DD) {
    gateServo.attach(servoPin);
    gateServo.write(90);
    delay(500);         // Allow movement
    gateServo.detach();
    delay(5000);
   // currentPos = 90;
   gateServo.attach(servoPin);
    gateServo.write(0);
    delay(500);
    gateServo.detach();
  } 
  else if(currentPos != 0){
      gateServo.attach(servoPin);
    gateServo.write(0);
    delay(500);
    gateServo.detach();
    currentPos = 0;
    
    }
    irrecv.resume(); // receive the next value
    }
 

}
