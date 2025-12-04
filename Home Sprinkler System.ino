const int Flame_sensor_left = 9;
const int Flame_sensor_right = 10;
const int Relay_pin = 5;

void setup() {
    Serial.begin(9600);
    
    pinMode(Flame_sensor_left, INPUT);
    pinMode(Flame_sensor_right, INPUT);
    pinMode(Relay_pin, OUTPUT);
    
    digitalWrite(Relay_pin, LOW); // Pump OFF initially
    Serial.println("Fire Fighting Robot Initialized");
}

void loop() {
    int flameLeft = digitalRead(Flame_sensor_left);
    int flameRight = digitalRead(Flame_sensor_right);
    
    Serial.print("Flame Left ");
    Serial.println(flameLeft);
    Serial.print("Flame Right ");
    Serial.println(flameRight);

    if (flameLeft == HIGH) {
        Serial.println("Fire detected at left");
        digitalWrite(Relay_pin, LOW); // Pump ON
        delay(4000); 
    }

    if (flameRight == HIGH) {
        Serial.println("Fire detected at right");
        digitalWrite(Relay_pin, LOW);
        delay(4000);
    }
    else
    {
      digitalWrite(Relay_pin, HIGH);
    }

    delay(300); // Small delay before next reading
}
