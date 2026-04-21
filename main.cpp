#include "mbed.h"
#include "arm_book_lib.h"

UnbufferedSerial uartUsb(USBTX, USBRX, 115200);

AnalogIn potentiometer(A0); 
AnalogIn lm35(A2);         
DigitalInOut sirenPin(PE_10); 
DigitalIn mq2(PE_12);      

float lm35Reading = 0.0;
float lm35TempC = 0.0;
float potentiometerReading = 0.0;
float Threshold = 0.0; 

//scaling formula for LM35 
float analogReadingScaledWithTheLM35Formula( float analogReading )
{
    return analogReading * 330.0;
}
//(ii) threshold from 0-100 
float potentiometerMapping( float analogValue )
{
    return analogValue * 100.0f;
}
//function to send a message to the serial monitor
void pcSerialComStringWrite( const char* str )
{
    uartUsb.write( str, strlen(str) );
}

int main()
{
    sirenPin.mode(OpenDrain);
    sirenPin.input(); 

    while( true ){
        //(i) continuous reading of sensors
        potentiometerReading = potentiometer.read();
        lm35Reading = lm35.read();
        lm35TempC = analogReadingScaledWithTheLM35Formula(lm35Reading);
        
        //(ii) adjust threshold dynamically 0-100 
        Threshold = potentiometerMapping(potentiometerReading);

        //(iii) evaluate sensor data 
        bool tempWarning = (lm35TempC > Threshold); //'tempWarning' becomes 1 when the temperature is higher than the threshold
        bool gasWarning = (!mq2); // gas detected so 'gasWarning' becomes 1

        //(iv) if either warning is triggered 
        if (tempWarning || gasWarning){//or gate for temperature or gas sensor
            sirenPin.output(); //activate buzzer
            sirenPin = LOW;

            if (tempWarning){
                pcSerialComStringWrite("Buzzer ON - Cause: Temperature\r\n"); // 
            }
            if (gasWarning){
                pcSerialComStringWrite("Buzzer ON - Cause: Gas\r\n"); // 
            }
        } 
        //(v) if no warnings are active
        else{
            sirenPin.input();//turn buzzer off      
            char liveReading[100];//show live readings
            sprintf(liveReading, "System Normal: Temperature: %.1f °C, threshold: %.1f\r\n", lm35TempC, Threshold);
            pcSerialComStringWrite(liveReading);
        }      
        delay(200); 
    }
}