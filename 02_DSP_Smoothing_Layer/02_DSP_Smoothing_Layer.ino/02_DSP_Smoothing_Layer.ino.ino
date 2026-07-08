const int PROBE_A=32;
const int PROBE_B=33;
const int PROBE_C=34;
const int PROBE_D=35;

const int OVERSAMPLE_COUNT=64;

enum SystemState{
  STATE_IDLE,
  STATE_SAFETY_CHECK,
  STATE_DSP_SMOOTHING,
  STATE_REPORT
};

SystemState currentState = STATE_SAFETY_CHECK;
uint32_t adcAccumulator = 0;
int sampleCounter = 0;
uint16_t finalValue = 0;

void setup() {
 Serial.begin(115200);
 pinMode(PROBE_A,INPUT);
 pinMode(PROBE_B,INPUT);
 pinMode(PROBE_C,INPUT);
 pinMode(PROBE_D,INPUT);

}

void loop() {
 int rawUnfiltered = analogRead(PROBE_B);
 switch (currentState) {
    
    case STATE_IDLE:
      break;

    case STATE_SAFETY_CHECK: {
      int safetyCheckRead = analogRead(PROBE_B);
      
      if (safetyCheckRead > 3500) { 
        Serial.print("CRITICAL ANOMALY: High Voltage Pre-Sweep Reading [");
        Serial.print(safetyCheckRead);
        Serial.println("]. Potential short-circuit. Halting execution to protect GPIO.");
        currentState = STATE_IDLE; 
      } else {
        Serial.println("[SAFETY PASSED]: No hazardous pre-existing short detected.");
      
        pinMode(PROBE_A, OUTPUT);
        digitalWrite(PROBE_A, HIGH); 
        delay(10);
        
        adcAccumulator = 0;
        sampleCounter = 0;
        currentState = STATE_DSP_SMOOTHING;
      }
      break;
    }

    case STATE_DSP_SMOOTHING:
      if (sampleCounter < OVERSAMPLE_COUNT) {
        adcAccumulator += analogRead(PROBE_B);
        sampleCounter++;
        delayMicroseconds(100);
      } 
      
      if (sampleCounter == OVERSAMPLE_COUNT) {
        finalValue = (adcAccumulator >> 6);
        currentState = STATE_REPORT;
      }
      break;

    case STATE_REPORT: {
      float measuredVoltage = (finalValue * 3.3) / 4095.0;
      Serial.print("Raw_Unfiltered:");
      Serial.print(rawUnfiltered);
      Serial.print(",");
      Serial.print("Filtered_DSP:");
      Serial.print(finalValue);
      Serial.print(",");
      Serial.print("Voltage_V:");
      Serial.println(measuredVoltage, 3);
    
      pinMode(PROBE_A, INPUT);
      delay(500);              
      currentState = STATE_SAFETY_CHECK;
      break;
    }
  }
}