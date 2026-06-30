#include <ESP8266WiFi.h>
#include "DHT.h"


// #define do_serial_prints

#define DHTPIN 2     // GPIO 2 pin of ESP8266
#define DHTTYPE DHT11  // DHT shield

const char* ssid     = "yourssid";
const char* password = "1111111111"; // fill the right value

const char* host = "yourssid";
const char* publicKey = "................";
const char* privateKey = "................";

// 11 is from https://github.com/IOT-MCU/ESP-01S-DHT11-v1.0
DHT dht(DHTPIN, DHTTYPE,11); // 30 is for cpu clock of esp8266 80Mhz


String macasstring;

void connect_if_needed() {
  if (WiFi.status() != WL_CONNECTED)
    {
#ifdef do_serial_prints      
     Serial.print("ESP8266 Connecting to ");
     Serial.println(ssid);
     Serial.println("");
     Serial.println("WiFi connected");      
#endif
     WiFi.begin(ssid, password);
#ifdef do_serial_prints      
      Serial.println("IP address: ");
      Serial.println(WiFi.localIP());
#endif
    }
}


void setup() {
  #ifdef do_serial_prints  
  Serial.begin(115200);
#endif

  dht.begin();
 
  delay(10);

  // We start by connecting to a WiFi network
#ifdef do_serial_prints  
  Serial.println();
  Serial.println();
  Serial.print("ESP8266 Connecting to ");
  Serial.println(ssid);
 #endif

 
 
  macasstring = WiFi.macAddress(); 
  #ifdef do_serial_prints  
  Serial.println(macasstring);
  #endif
  

  

}

void loop() {
  delay(5000);
  connect_if_needed();
  // Reading temperature or humidity takes about 250 milliseconds!
  // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
  float h = dht.readHumidity();
  // Read temperature as Celsius
  float t = dht.readTemperature();
  // Read temperature as Fahrenheit
  float f = dht.readTemperature(true);
 
  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t)) {
    #ifdef do_serial_prints  
    Serial.println("Failed to read from DHT sensor!");
    #endif
  }
 #ifdef do_serial_prints  
  Serial.print("Humidity: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.print(" *C ");
 
  Serial.print("connecting to ");
  Serial.println(host);
 #endif
  // Use WiFiClient class to create TCP connections
  WiFiClient client;
  const int httpPort = 80;
  if (!client.connect(host, httpPort)) {
    #ifdef do_serial_prints  
    Serial.println("connection failed");
    #endif
  }else{
 
  // We now create a URI for the request
  String url = "/input/";
 //  url += publicKey;
 // url += "?private_key=";
 // url += privateKey;
  url += "?temp=";
  url += f;
  url += "&hum=";
  url += h;
  url += "&mac=";
  url += macasstring;

 #ifdef do_serial_prints  
  Serial.print("Requesting URL: ");
  Serial.println(url);
 #endif
  // This will send the request to the server
  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");
  delay(10);
 
  // Read all the lines of the reply from server and print them to Serial
  while(client.available()){
    String line = client.readStringUntil('\r');
    #ifdef do_serial_prints  
    Serial.print(line);
    #endif
  }
 #ifdef do_serial_prints  
  Serial.println();
  Serial.println("closing connection");
  #endif
  delay(600000); // Send data every 10 minutes
   }
}
 
