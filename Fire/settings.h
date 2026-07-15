#ifndef Settings_h
#define Settings_h
#define RELAY_TIME 30000   // время работы реле в миллисекундах

// ---------------- WiFi ----------------
const char *ssid = "POCO X6";
const char *pass = "AV2HffPaHe";

// ---------------- Relay ----------------
#define PIN_RELAY 4

// ---------------- RC522 ----------------
#define RC522_SS   5
#define RC522_RST  22

// ---------------- Network ----------------
const IPAddress outIp(192,168,0,3);

const unsigned int localPort = 7033;
const unsigned int outPort   = 7034;

IPAddress local_IP(192,168,0,39);
IPAddress gateway(192,168,0,1);
IPAddress subnet(255,255,255,0);

// ---------------- OSC ----------------
const char command_state[]  = "/hall3/torch/fire/on";
const char command_state2[] = "/hall3/torch/fire/off";

// ---------------- NFC ----------------
// Пока оставьте пустыми.
// Сначала считайте UID карт, затем вставьте сюда.
const String nfc_UID  = "7369140D";
const String nfc_UID2 = "B3BE8934";
//const String nfc_UID3 = "";
//const String nfc_UID4 = "";
//const String nfc_UID5 = "";
//const String nfc_UID6 = "";
//const String nfc_UID7 = "";
//const String nfc_UID8 = "";

#endif
