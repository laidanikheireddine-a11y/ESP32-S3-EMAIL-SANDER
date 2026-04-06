#include <Arduino.h>
#include <WiFi.h>
#include <ESP_Mail_Client.h>

#define WIFI_SSID "Realme 7 Pro Wifi"
#define WIFI_PASSWORD "12121212"

#define SMTP_HOST "smtp.gmail.com"
#define SMTP_PORT 465 

#define AUTHOR_EMAIL "laidanikhireddine@gmail.com" 
#define AUTHOR_PASSWORD "lybc hxep bjsc rieq" 

#define RECIPIENT_EMAIL "laidanikheireddine@gmail.com"

SMTPSession smtp;

void setup() {
  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi Connected!");

  Session_Config config;
  config.server.host_name = SMTP_HOST;
  config.server.port = SMTP_PORT;
  config.login.email = AUTHOR_EMAIL;
  config.login.password = AUTHOR_PASSWORD;
  config.login.user_domain = "";

  SMTP_Message message;
  message.sender.name = "ESP32 Notification System";
  message.sender.email = AUTHOR_EMAIL;
  message.subject = "ESP32 Test Email";
  message.addRecipient("User", RECIPIENT_EMAIL);
  message.text.content = "Hello! This is a test email sent from ESP32 using VS Code and PlatformIO.";

  if (!smtp.connect(&config)) {
    Serial.printf("Connection error, Status Code: %d, Error Code: %d, Reason: %s\n", smtp.statusCode(), smtp.errorCode(), smtp.errorReason().c_str());
    return;
  }

  if (!MailClient.sendMail(&smtp, &message)) {
    Serial.println("Error sending Email, " + smtp.errorReason());
  } else {
    Serial.println("Email sent successfully!");
  }
}


void loop() {
}