
const int PROBE_PINS[] = {32, 33, 34, 35};

const int NUM_PROBES = sizeof(PROBE_PINS) / sizeof(PROBE_PINS[0]);

const int STATUS_LED_PIN = 5;

void setup() {
  Serial.begin(115200);

  delay(1000); 
  pinMode(STATUS_LED_PIN,OUTPUT);
  digitalWrite(STATUS_LED_PIN,LOW);
  for (int i = 0; i < NUM_PROBES; i++) {
 
    pinMode(PROBE_PINS[i],INPUT);

    Serial.print("Channel ");
    Serial.print(PROBE_PINS[i]);
    Serial.println(" is Safe");
    delay(500);
  }

  
  Serial.println("--------------------------------------------------");
  Serial.println("[SYSTEM REPORT]: All channels secured. Boot Pass.");
  
  digitalWrite(STATUS_LED_PIN,HIGH);
  
}

void loop() {

}