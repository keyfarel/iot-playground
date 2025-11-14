#include "DHT.h"

// ===========================
// Konfigurasi Pin & Sensor
// ===========================
#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 34
#define BUZZER_PIN 25
#define LED_PIN 23

DHT dht(DHTPIN, DHTTYPE);

void setup()
{
  Serial.begin(115200);
  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("=== Sensor DHT11 + Soil Moisture + Buzzer + LED ===");
}

void loop()
{
  // Baca sensor DHT11
  float kelembapanUdara = dht.readHumidity();
  float suhu = dht.readTemperature();

  // Baca sensor tanah
  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = map(soilRaw, 4095, 0, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  // Tampilkan data udara
  if (isnan(kelembapanUdara) || isnan(suhu))
  {
    Serial.println("[ERROR] Gagal membaca DHT11!");
  }
  else
  {
    Serial.printf("[INFO] Suhu Udara       : %.1f °C\n", suhu);
    Serial.printf("[INFO] Kelembapan Udara : %.1f %%\n", kelembapanUdara);
  }

  // Tampilkan data tanah
  Serial.printf("[INFO] Kelembapan Tanah : %d %% (Raw: %d)\n", soilPercent, soilRaw);

  // Logika buzzer & LED
  if (soilPercent == 0)
  {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    Serial.println("[ALERT] Tanah kering! Buzzer & LED aktif.");
  }
  else
  {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    Serial.println("[INFO] Tanah lembap. Buzzer & LED mati.");
  }

  Serial.println("----------------------------------------");
  delay(2000);
}