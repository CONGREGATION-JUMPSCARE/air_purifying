#include <config.h>

void read(){
    int sen_val = analogRead(A0);
    float percent = map(sen_val, 0, 1023, 0, 100);   

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Air quality:");
    lcd.setCursor(12, 0);
    lcd.print(percent, 0);
    lcd.setCursor(15, 0);
    lcd.print("%");
    Serial.println(sen_val);

    lcd.setCursor(0, 1);
    lcd.print("Status: ");
    if (percent < 30){
        lcd.setCursor(7, 1);
        lcd.print("Good");
    }
    else if (percent >= 25 && percent < 35){
        lcd.setCursor(8, 1);
        lcd.print("Moderate");
    }
    else if (percent >= 35 && percent < 70){
        lcd.setCursor(7, 1);
        lcd.print("DANGEROUS");
        digitalWrite(buzzer, HIGH); //Buzzer ON
        digitalWrite(led, HIGH); //LED ON
        delay(1000);
        digitalWrite(buzzer, LOW); //Buzzer OFF    
        digitalWrite(led, LOW); //LED OFF    
    }
    else{
        lcd.setCursor(0, 1);
        lcd.print("Bro still alive?");
        digitalWrite(buzzer, HIGH); //Buzzer ON
        digitalWrite(led, HIGH); //LED ON
        delay(500);
        digitalWrite(buzzer, LOW); //Buzzer OFF
        digitalWrite(led, LOW); //LED OFF
    }
    delay(200);
}

void absord(){
    analogWrite(enA, 5000);
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
}

void stop(){
    analogWrite(enA, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
}

void operate(){
    read();
    if (button.toggled()){
        if (button.read() == Button::PRESSED){
            stop();
            delay(200);
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Scanning...");
            absord();
            delay(120000);
            stop();            
            delay(200);
            read();
        }
    } 
    else {
        stop();
        read();
        delay(200);
    }
}