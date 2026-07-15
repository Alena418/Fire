#if CONFIG_FREERTOS_UNICORE
#define ARDUINO_RUNNING_CORE 0
#else
#define ARDUINO_RUNNING_CORE 1
#endif

#include "settings.h"

#include <WiFi.h>
#include <WiFiUdp.h>

#include <OSCMessage.h>
#include <OSCBundle.h>
#include <OSCData.h>

#include <SPI.h>
#include <MFRC522.h>

#include <sstream>
#include <iomanip>

WiFiUDP Udp;

MFRC522 mfrc522(RC522_SS, RC522_RST);

OSCErrorCode error;

TaskHandle_t Task1;

unsigned int relayState = LOW;

String tagId = "";

void Task1code(void *pvParameters);
void readOSC();
void readNFC();
void sendOSC(const char *str, float value);
void initWifi();
static void WiFiEvent(WiFiEvent_t event);
void relay(OSCMessage &msg);

void setup()
{
    Serial.begin(115200);

    pinMode(PIN_RELAY, OUTPUT);
    digitalWrite(PIN_RELAY, LOW);

    SPI.begin(18,19,23,RC522_SS);
    mfrc522.PCD_Init();

    Serial.println("RC522 initialized");

    WiFi.onEvent(WiFiEvent);
    initWifi();

    xTaskCreatePinnedToCore(
        Task1code,
        "Task1",
        10000,
        NULL,
        1,
        &Task1,
        ARDUINO_RUNNING_CORE);
}

void loop()
{
    readNFC();
}

void readNFC()
{
    if (!mfrc522.PICC_IsNewCardPresent())
        return;

    if (!mfrc522.PICC_ReadCardSerial())
        return;

    tagId = "";

    for (byte i = 0; i < mfrc522.uid.size; i++)
    {
        if (mfrc522.uid.uidByte[i] < 0x10)
            tagId += "0";

        tagId += String(mfrc522.uid.uidByte[i], HEX);
    }

    tagId.toUpperCase();

    Serial.print("UID = ");
    Serial.println(tagId);

    if (
        tagId == nfc_UID ||
        tagId == nfc_UID2
    )
    {
        Serial.println("Access granted");

        relayState = HIGH;
        digitalWrite(PIN_RELAY, HIGH);

        sendOSC(command_state, relayState);

        delay(RELAY_TIME);

        relayState = LOW;
        digitalWrite(PIN_RELAY, LOW);

        sendOSC(command_state2, relayState);
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();

    delay(500);
}

void readOSC()
{
    int size = Udp.parsePacket();

    if (size > 0)
    {
        OSCMessage msg;

        while (size--)
            msg.fill(Udp.read());

        if (!msg.hasError())
            msg.dispatch(command_state2, relay);
    }
}

void Task1code(void *pvParameters)
{
    for (;;)
        readOSC();
}

void relay(OSCMessage &msg)
{
    relayState = msg.getInt(0);

    digitalWrite(PIN_RELAY, relayState);

    sendOSC(command_state2, relayState);
}

void sendOSC(const char *str, float value)
{
    OSCMessage msg(str);

    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << value;

    msg.add(ss.str().c_str());

    Udp.beginPacket(outIp, outPort);
    msg.send(Udp);
    Udp.endPacket();

    msg.empty();
}

void initWifi()
{
    WiFi.config(local_IP, gateway, subnet);

    WiFi.begin(ssid, pass);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println(WiFi.localIP());

    Udp.begin(localPort);
}

static void WiFiEvent(WiFiEvent_t event)
{
    switch(event)
    {
        case WIFI_EVENT_STA_CONNECTED:
            Serial.println("WiFi connected");
            break;

        case WIFI_EVENT_STA_DISCONNECTED:
            Serial.println("WiFi disconnected");
            WiFi.disconnect();
            WiFi.reconnect();
            break;

        default:
            break;
    }
}
