
#include <WiFi.h>
#include <PubSubClient.h>

// WiFi details
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT details
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "upstartinterns/esp32/ldr/oviya726r";

// ESP32 pins
#define LDR_PIN 34
#define LED_PIN 4

WiFiClient espClient;
PubSubClient client(espClient);

// Timer variables
unsigned long previousMqttAttempt = 0;
unsigned long previousWifiAttempt = 0;
unsigned long previousLdrTime = 0;
unsigned long previousPrintTime = 0;
unsigned long previousBufferTime = 0;

const unsigned long wifiRetryInterval = 5000;
const unsigned long mqttRetryInterval = 5000;
const unsigned long ldrInterval = 500;
const unsigned long printInterval = 1500;
const unsigned long bufferSendInterval = 500;

// Sensor variables
int ldrValue = 0;
bool ledStatus = false;

// Offline buffer
const int BUFFER_SIZE = 20;
int offlineBuffer[BUFFER_SIZE];
int bufferCount = 0;

// WiFi connection
void connectWiFi()
{
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);
}

// MQTT reconnection
void reconnectMQTT()
{
    if (WiFi.status() == WL_CONNECTED && !client.connected())
    {
        Serial.println("Connecting to MQTT...");

        if (client.connect("ESP32_LDR_Client"))
        {
            Serial.println("MQTT Connected!");
        }
        else
        {
            Serial.println("MQTT Connection Failed");
        }
    }
}

// Store offline readings
void storeReading(int value)
{
    if (bufferCount < BUFFER_SIZE)
    {
        offlineBuffer[bufferCount] = value;
        bufferCount++;
        Serial.println("Reading stored in buffer");
    }
    else
    {
        Serial.println("Buffer Full!");
    }
}

// Publish sensor readings
void publishReading(int value)
{
    char message[50];

    snprintf(message, sizeof(message),
             "{\"ldr\":%d}", value);

    if (client.connected())
    {
        if (client.publish(mqtt_topic, message))
        {
            Serial.print("Published: ");
            Serial.println(message);
        }
        else
        {
            Serial.println("Publish Failed!");
            storeReading(value);
        }
    }
    else
    {
        Serial.println("Offline - Storing Reading");
        storeReading(value);
    }
}

// Send buffered readings after reconnection
void sendBufferedReadings()
{
    unsigned long currentTime = millis();

    if (client.connected() && bufferCount > 0 &&
        currentTime - previousBufferTime >= bufferSendInterval)
    {
        previousBufferTime = currentTime;

        char message[50];

        snprintf(message, sizeof(message),
                 "{\"ldr\":%d}", offlineBuffer[0]);

        if (client.publish(mqtt_topic, message))
        {
            Serial.print("Buffered Reading Sent: ");
            Serial.println(message);

            for (int i = 0; i < bufferCount - 1; i++)
            {
                offlineBuffer[i] = offlineBuffer[i + 1];
            }

            bufferCount--;
        }
    }
}

// Setup
void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);

    client.setServer(mqtt_server, 1883);

    connectWiFi();
}

// Main loop
void loop()
{
    unsigned long currentTime = millis();

    // WiFi reconnection
    if (WiFi.status() != WL_CONNECTED)
    {
        if (currentTime - previousWifiAttempt >= wifiRetryInterval)
        {
            previousWifiAttempt = currentTime;
            connectWiFi();
        }
    }

    // MQTT reconnection
    else if (!client.connected())
    {
        if (currentTime - previousMqttAttempt >= mqttRetryInterval)
        {
            previousMqttAttempt = currentTime;
            reconnectMQTT();
        }
    }

    // Maintain MQTT connection
    client.loop();

    // Send buffered readings
    sendBufferedReadings();

    // Read LDR every 500 ms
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

        publishReading(ldrValue);
    }

    // Print status every 1500 ms
    if (currentTime - previousPrintTime >= printInterval)
    {
        previousPrintTime = currentTime;

        Serial.print("LDR Value: ");
        Serial.println(ldrValue);

        Serial.print("Buffer Count: ");
        Serial.println(bufferCount);

        if (ledStatus)
        {
            Serial.println("LIGHT ON");
        }
        else
        {
            Serial.println("LIGHT OFF");
        }
    }
}
