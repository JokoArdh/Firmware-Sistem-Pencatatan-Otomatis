#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_I2CDevice.h>
#include <SPI.h>
#include <Wire.h>
#include <ESP8266WiFi.h> // library untuk memanggil wifi di esp8266
#include <WiFiClientSecure.h> // wifi ini untuk autentikasi telegrambot
#include <WiFiClient.h>
#include <ESP8266HTTPClient.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <ThingSpeak.h>

#define BOTtoken "7131073205:AAFW9SRquJM7Y02rW3yFHfnn9u3Pr1JtoWo"
// #define idChat1 "1058870818"
#define idChat2 "5478653140"
#define idChat3 "6607707821"

X509List cert(TELEGRAM_CERTIFICATE_ROOT);
WiFiClientSecure client;
WiFiClient clientt;
UniversalTelegramBot bot(BOTtoken, client);

LiquidCrystal_I2C lcd(0x27, 16, 2);
//define pin sensor proximiy dan buzzer
int proximityPin = D2;
int buzzerPin = D0;
float count = 0;
//membuat interval dan parameter waktu
const int interval = 180000; // 3 menit dalam milisecond
unsigned long before = 0;
unsigned long lastRiset = 0;
unsigned long lastMessageTime = 0;

//membuat koneksi wifi
const char* ssid = "Redmiii";
const char* password = "";
// const char* serverURL = "http://172.20.10.5:8000/api/data"; ini berlaku ketika website masihh local
//koneksi via hosting dibawah ini
const char* serverURL = "http://countingtarget.my.id/api/data"; //pada kasus ini url hosting https itu ditulis http
const char* contentType = "application/json";

//API Thingspeak
long myChannelNumber = 2561175;
const char* myApi = "T2N5JCZW1QRHIW7P";

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  delay(1000);
  Serial.println();
  Serial.println();
  Serial.print("connecting to :");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  client.setTrustAnchors(&cert);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println(".");
  }
  Serial.println();
  Serial.println("Wifi Connected");
  Serial.print("IP Address : ");
  Serial.println(WiFi.localIP());

  pinMode(proximityPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Status: ");


  //config NTP untuk telegram
   Serial.print("Retrieving time: ");
  configTime(0, 0, "pool.ntp.org"); // get UTC time via NTP
  time_t now = time(nullptr);
  while (now < 24 * 3600)
  {
    Serial.print(".");
    delay(100);
    now = time(nullptr);
  }
  Serial.println(now);
}

void loop() {
  // put your main code here, to run repeatedly:
  int value = digitalRead(proximityPin);

if(value == 0){
  count++;
  digitalWrite(buzzerPin, HIGH);
}else{
  digitalWrite(buzzerPin, LOW);
}
//percabangan waktu untuk riset otomatis
unsigned long waktuNow = millis();
if (waktuNow - before >= interval)
{ 
  if(count > 0){
    
    //Pengrimiman ke Telegram
  // lastMessageTime = interval;
  // String pesan = "jumlah hasil sensor " + String(count);
  // bot.sendMessage(idChat1, pesan, "");
  // Serial.println("pesan terkirim ke telegram 1");

  lastMessageTime = interval;
  String pesan1 = "jumlah hasil sensor " + String(count);
  bot.sendMessage(idChat2, pesan1, "");
  Serial.println("pesan terkirim ke telegram 2 pak aziz");

  lastMessageTime = interval;
  String pesan2 = "jumlah hasil sensor " + String(count);
  bot.sendMessage(idChat3, pesan2, "");
  Serial.println("pesan terkirim ke telegram 3 Farid");

//KOneksi Ke Endpoint API Laravel
HTTPClient http;
http.begin(clientt, serverURL);
http.addHeader("Content-Type", contentType);

//creating data
String postData = "{\"data\":" + String(count) + "}";

Serial.print("sending data :");
Serial.println(postData);

int httpResponseCode = http.POST(postData);
if(httpResponseCode > 0){
  String response = http.getString();
  Serial.println("HTTP Response Code : " + String(httpResponseCode));
  Serial.println("Response : "+ response);
}else{
  Serial.print("Error Sending Data : ");
  Serial.println(httpResponseCode);
}
http.end();

//Koneksi nalitik ke Thingspeak
ThingSpeak.begin(clientt);
ThingSpeak.writeField(myChannelNumber, 1, String(count), myApi);

 count = 0; //riset cont ke 0
 lastRiset = waktuNow; //update riset time
 before = waktuNow; //perbarui waktu terakhir u perhitungan berikutnya
  }else{
  //jika sensor tidak mendeteksi apapun
  lastMessageTime = interval;
  String pesan = "Tidak ada data masuk ";
  bot.sendMessage(idChat2, pesan, "");
  Serial.println("pesan terkirim ke telegram 2 pak aziz");

  lastMessageTime = interval;
  String pesan0 = "Tidak ada data masuk ";
  bot.sendMessage(idChat3, pesan0, "");
  Serial.println("pesan terkirim ke telegram 3 farid");

  count = 0; //riset cont ke 0
  lastRiset = waktuNow; //update riset time
  before = waktuNow; //perbarui waktu terakhir u perhitungan berikutnya
  }

}
lcd.setCursor(7, 0);
lcd.print(count);
delay(500);

}
