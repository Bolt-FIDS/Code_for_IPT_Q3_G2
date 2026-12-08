/*

    " Ardunino Code for Group #2 - GFA's IMPACT LABS Quarter #3 "
    or simply "Code_for_IPT_Q3_G2"

    CODED BY: De Vera Francis Ivan S. - 10 Jerusalem
    FIRST CREATED: 12/5/2026

    VERSION: 1.1 (Last Updated: 12/8/2026) [FINALIZED: 7:40pm 12/8/2026]

    INTENDED PURPOSE: This code is made to receive the IR signal from an external IR remote
    controller and modify external outputs.

    LANGUAGE: C++ (C-plus-plus)

    INTENDED MICROCONTROLLER: Arduino UNO
    INTENDED PERIPHERALS: IR Remote Controller
    INTENDED INPUTS: IR Receiver Module
    INTENDED OUTPUTS: Servo Motor, Stepper Motor

    MISSING INTENDED COMPONENTS:
    - Stepper Motor - REASON: Current Stepper Motor in stock was malfunctioning, had to use a non-Stepper Motor substitute
    
*/

/*

    Sources of Inspiration:
    
    Robots and Dinasours. (2023, January 16). "IR Remote with Arduino Uno". Youtube. 
    https://www.youtube.com/watch?v=q97VE3oEwIc

    HuHamster. (2026, May 23). "Arduino IR Sensor Tutorial: Decode Any TV Remote" Youtube.
    https://www.youtube.com/watch?v=3xhKccX-nkY

    Example Code 1 (By: RobotsDinosours. (2023). "IRRemote.ino". Github.
    https://github.com/RobotsDinosaurs/Arduino/blob/main/IRRemote/IRRemote.ino)

    Example Code 2 (By: HuHamster. (2026, May 23). "ir_receiver". Github. 
    https://github.com/HuHamster/ir_receiver)

    Courtesy to the Arduino team information regarding the parts and its code

*/

// Incldues the necessary libraries for the IRremote, Servo, and Stepper modules respectively
#include <IRremote.hpp>
#include <Servo.h>

// Pin of the IR Receiver Module
const uint8_t IR_RECEIVE_PIN = 6;

/* ALL STARTING CODE FOR THE SERVO: */

// Name of the Servo
Servo finger;

// Replaceable Variable of the degree for the Servo motor
int degree = 0;

// MISC CODE:

// Replacable String
String currentState = "";

// RUNS ONCE
void setup()
{
    Serial.begin(9600);
    IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); // Start the receiver
    finger.attach(3);
    finger.write(0);
}

// RUNS EVERY ITERATION OF THE LOOP
void loop(){
    if (IrReceiver.decode()) // This if statement checks when the IR receiver module receives an IR command from a remote
    {
        Serial.println(IrReceiver.decodedIRData.command, HEX); // Prints information about a sent IR command
        IrReceiver.printIRResultShort(&Serial); // Optional use new print version
        
    switch(IrReceiver.decodedIRData.command) // "Switches" between "cases" depending on the received IR command
    {
        case 0x45: //Keypad button "1"
            currentState = "1";
            Serial.println(currentState);
            finger.write(45);
            break;
        case 0x46: //Keypad button "2"
            currentState = "2";
            Serial.println(currentState);
            finger.write(90);
            break;
        case 0x47: //Keypad button "3"
            currentState = "3";
            Serial.println(currentState);
            finger.write(180);
            break;
        case 0x44: //Keypad button "4"
            currentState = "4";
            Serial.println(currentState);
            break;
        case 0x40: //Keypad button "5"
            currentState = "5";
            Serial.println(currentState);
            delay(500);
            break;
        case 0x43: //Keypad button "6"
            currentState = "6";
            Serial.println(currentState);
            break;
        case 0x18: //Keypad button "[UP_ARROW]"
            degree += 10;
            finger.write(degree);
            currentState = "Up";
            Serial.println(currentState);
            break;
        case 0x52: //Keypad button "[DOWN_ARROW]"
            degree -= 10;
            finger.write(degree);
            currentState = "Down";
            Serial.println(currentState);
            break;
        case 0xD: //Keypad button "#"
            Serial.println("#");
            finger.write(80);
            break;
        case 0x16: //Keypad button "*"
            Serial.println("*");
            finger.write(180);
            break;
        default: //Default case if no IR command matches its corresponding Command Code
            Serial.println("Unknown Command");
            break;
    }

    IrReceiver.resume(); // Enable receiving of the next value
    }
}

/*

  IR Remote Controller Raw Data Codes AND Command Codes:
  1 = 0xBA45FF00 AND 0x45
  2 = 0xB946FF00 AND 0x46
  3 = 0xB847FF00 AND 0x47
  4 = 0xBB44FF00 AND 0x44
  5 = 0xBF40FF00 AND 0x40
  6 = 0xBC43FF00 AND 0x43
  7 = 0xF807FF00 AND 0x7
  8 = 0xEA15FF00 AND 0x15
  9 = 0xF609FF00 AND 0x9
  0 = 0xE619FF00 AND 0x19
  * = 0xE916FF00 AND 0x16
  # = 0xF20DFF00 AND 0xD
  [UP_ARROW] = 0xE718FF00 AND 0x18
  [DOWN_ARROW] = 0xAD52FF00 AND 0x52
  [LEFT_ARROW] = 0xF708FF00 AND 0x8
  [RIGHT_ARROW] = 0xA55AFF00 AND 0x5A
  OK = 0xE31CFF00 AND 0x1C

*/