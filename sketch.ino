#define BLYNK_TEMPLATE_ID "TMPL647i-ZCQO"
#define BLYNK_TEMPLATE_NAME "SMART PARKING"
#define BLYNK_AUTH_TOKEN "F0ksYnM9o2KdHGWrXCvjrJbgaBOzBoRm"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define TRIG_PIN 5
#define ECHO_PIN 18

#define LED_HIJAU 2
#define LED_MERAH 4

long bacaJarak()
{
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long durasi = pulseIn(ECHO_PIN, HIGH);

  long jarak = durasi * 0.034 / 2;

  return jarak;
}

void setup()
{
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_HIJAU, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);

  digitalWrite(LED_HIJAU, LOW);
  digitalWrite(LED_MERAH, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Blynk.virtualWrite(V0,"KOSONG");
  Blynk.virtualWrite(V1,0);
  Blynk.virtualWrite(V2,0);
}

void loop()
{
  Blynk.run();

  long jarak = bacaJarak();

  Serial.print("Jarak : ");
  Serial.print(jarak);
  Serial.println(" cm");

  Blynk.virtualWrite(V1, jarak);

  if(jarak <= 10)
  {
      digitalWrite(LED_MERAH, HIGH);
      digitalWrite(LED_HIJAU, LOW);

      Blynk.virtualWrite(V0,"TERISI");
      Blynk.virtualWrite(V2,1);
  }
  else
  {
      digitalWrite(LED_HIJAU, HIGH);
      digitalWrite(LED_MERAH, LOW);

      Blynk.virtualWrite(V0,"KOSONG");
      Blynk.virtualWrite(V2,0);
  }

  delay(1000);
}