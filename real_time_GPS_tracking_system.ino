#include <WiFiManager.h>      // Library for managing WiFi configuration
#include <ArduinoJson.h>      // JSON handling library
#include <PubSubClient.h>     // MQTT client library
#include <WiFiClientSecure.h> // Secure WiFi client (for SSL/TLS connections)
#include <TinyGPSPlus.h>      // GPS parsing library
#include <HardwareSerial.h>   // Hardware serial for extra UART

// Flag for WiFiManager mode (blocking or non-blocking)
bool wm_nonblocking = false; 

// WiFiManager objects
WiFiManager wm; 
WiFiManagerParameter custom_field; 

// GPS object and secondary UART instance
TinyGPSPlus gps;
HardwareSerial SerialGPS(1);  // Use UART1 for GPS module

// ======================== MQTT Configuration ========================
const char* mqtt_server = "a07a6fff42de4e72968999f448c09e7c.s1.eu.hivemq.cloud"; 
const int mqtt_port = 8883;  // Secure MQTT port
const char* mqtt_username = "hoaidatne";     
const char* mqtt_password = "Hoaidat2004@";  

WiFiClientSecure espClient;  // Secure WiFi client
PubSubClient client(espClient);  // MQTT client using secure connection

// ======================== SETUP ========================
void setup() {
  WiFi.mode(WIFI_STA); // Set WiFi mode to Station (only connect to AP, no hotspot)
  Serial.begin(115200);
  Serial.setDebugOutput(true);  
  delay(3000);
  Serial.println("\nStarting...");

  // Uncomment to erase all saved WiFi credentials
  // wm.resetSettings(); 

  // Enable non-blocking config portal if desired
  if(wm_nonblocking) wm.setConfigPortalBlocking(false);

  // ===== Custom HTML field in config portal =====
  const char* custom_radio_str = 
      "<br/><label for='customfieldid'>Choose option</label>"
      "<input type='radio' name='customfieldid' value='1' checked> One<br>"
      "<input type='radio' name='customfieldid' value='2'> Two<br>"
      "<input type='radio' name='customfieldid' value='3'> Three";
  new (&custom_field) WiFiManagerParameter(custom_radio_str);
  wm.addParameter(&custom_field);
  wm.setSaveParamsCallback(saveParamCallback); // Callback when parameters are saved

  // ===== Customize WiFiManager menu =====
  std::vector<const char *> menu = {"wifi","info","param","sep","restart","exit"};
  wm.setMenu(menu);

  // Use dark theme for config portal
  wm.setClass("invert");

  // Set config portal timeout to 30 seconds
  wm.setConfigPortalTimeout(30);

  // ===== Try connecting to saved WiFi, otherwise start AP =====
  bool res;
  res = wm.autoConnect("Connect-hoaidat", "16032004"); // AP name & password

  if(!res) {
    Serial.println("WiFi connection failed or timed out.");
    // Optional: restart ESP here
    // ESP.restart();
  } 
  else {
    Serial.println("WiFi connected successfully!");
  }

  // ===== Initialize GPS UART =====
  SerialGPS.begin(9600, SERIAL_8N1, 16, 17); // baudrate, RX pin, TX pin

  // ===== MQTT Secure Connection Setup =====
  espClient.setInsecure(); // Disable certificate verification (for testing)
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback); 
}

// ======================== Helper Functions ========================

// Retrieve parameter value from WiFiManager form
String getParam(String name){
  String value;
  if(wm.server->hasArg(name)) {
    value = wm.server->arg(name);
  }
  return value;
}

// Callback when custom parameter is saved
void saveParamCallback(){
  Serial.println("[CALLBACK] Parameters saved");
  Serial.println("PARAM customfieldid = " + getParam("customfieldid"));
}

// ======================== MQTT Functions ========================

// Reconnect to MQTT broker if disconnected
void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientID = "ESPClient-";
    clientID += String(random(0xffff), HEX);

    if (client.connect(clientID.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("connected");
      client.subscribe("esp32/client"); // Subscribe to topic
    } 
    else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" - retry in 5 seconds");
      delay(5000);
    }
  }
}

// MQTT callback when a message is received
void callback(char* topic, byte* payload, unsigned int length) {
  String incomingMessage = "";
  for (int i = 0; i < length; i++) incomingMessage += (char)payload[i];
  Serial.println("Message arrived [" + String(topic) + "]: " + incomingMessage);

  // Convert incoming string to integer
  int intValue = incomingMessage.toInt();
  Serial.print("As integer: ");
  Serial.println(intValue);
}

// Publish MQTT message to a topic
void publishMessage(const char* topic, String payload, boolean retained){
  if(client.publish(topic, payload.c_str(), true))
    Serial.println("Message published [" + String(topic) + "]: " + payload);
}

// ======================== GPS + MQTT ========================

unsigned long lastSend = 0;
float latitude;
float longitude;

// Read GPS data and send via MQTT every 5 seconds
void GPS_SEND_MQTT() {
  while (SerialGPS.available() > 0) {
    gps.encode(SerialGPS.read());
  }

  if (gps.location.isUpdated() && gps.location.isValid() && gps.location.age() < 10000) {
    if (millis() - lastSend > 5000) {  
      latitude = gps.location.lat();
      longitude = gps.location.lng();

      Serial.print("Latitude: ");
      Serial.println(latitude, 6);
      Serial.print("Longitude: ");
      Serial.println(longitude, 6);

      publishMessage("latitude", String(latitude, 6), true);
      publishMessage("longitude", String(longitude, 6), true);

      lastSend = millis();
    }
  }
}

// ======================== LOOP ========================
void loop() {
  // Required for non-blocking WiFiManager
  if(wm_nonblocking) wm.process(); 

  // Maintain MQTT connection
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Send GPS data via MQTT
  GPS_SEND_MQTT();
}
