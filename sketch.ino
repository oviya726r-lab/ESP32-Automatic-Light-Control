
#define LDR_PIN 2
#define LED_PIN 4

unsigned long previousLdrTime = 0;
unsigned long previousPrintTime = 0;

const unsigned long ldrInterval = 500;
const unsigned long printInterval = 1500;

int ldrValue = 0;
bool ledStatus = false;

void setup()
{
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
}

void loop()
{
    unsigned long currentTime = millis();

    // Read LDR and control LED every 500 ms
    if (currentTime - previousLdrTime >= ldrInterval)
    {
        previousLdrTime = currentTime;

        ldrValue = analogRead(LDR_PIN);

        if (ldrValue < 2000)
        {
            digitalWrite(LED_PIN, HIGH);
            ledStatus = true;
        }
        else
        {
            digitalWrite(LED_PIN, LOW);
            ledStatus = false;
        }
    }

    // Print values and LED status every 1500 ms
    if (currentTime - previousPrintTime >= printInterval)
    {
        previousPrintTime = currentTime;

        Serial.print("LDR Value: ");
        Serial.println(ldrValue);

        if (ledStatus == true)
        {
            Serial.println("LIGHT ON");
        }
        else
        {
            Serial.println("LIGHT OFF");
        }
    }
}
 
