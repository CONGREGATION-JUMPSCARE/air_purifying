#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Button.h>

// Components pins:
Button button(11); //Button

LiquidCrystal_I2C lcd(0x27, 16, 2); //LCD

int const buzzer = 3; //Buzzer
int const led = 12; //LED

// Motor A connections
int enA = 9;
int in1 = 8;
int in2 = 7;

void utilization(){
    Serial.begin(115200);
    //lcd start screen
    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    
    // Countdown 
    int hashCount = 0;
    
    for (int i = 32; i >= 0; i--){
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Start after ");
        lcd.setCursor(12, 0);
        lcd.print(i);

        lcd.setCursor(14, 0);
        lcd.print("s");

        if (i % 2 == 0 && i < 32){
        hashCount++;
        }
    
        if (hashCount > 0){
        lcd.setCursor(0, 1);
        for (int j = 0; j < hashCount; j++){
            lcd.print("#");
        }
    }
    tone(buzzer,600); //Buzzer ON
    delay(200);
    noTone(buzzer); //Buzzer OFF
    
    // Buzzer with faster speed in last 5 sec
    if (i <= 5 && i > 0) {
        delay(300); 
    } else {
        delay(1000); 
    }
    
    }

    button.begin(); //Button
    pinMode(buzzer, OUTPUT); //Buzzer

    // Fan
    pinMode(enA, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);

    // Run a fan for a little bit (like a PC lmao :v)
    analogWrite(enA, 1023);
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW); 
    delay(2000);
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW); 
    delay(1000);

    pinMode(led, OUTPUT); //LED
}