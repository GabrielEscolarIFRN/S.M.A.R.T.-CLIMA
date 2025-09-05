#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;

float voltage = 0.0;
float tensao_rms = 0.0;

// Calibração baseada em:
// 219.5V RMS correspondem a 1.20V RMS => pico ≈ 1.697V
float multiplicador = 97.621;  // 311.41 / 3.19
float resolução = 0.085;
float zero = 13362;

void setup() {
  delay(2000);
  Serial.begin(115200);

  // SCL = GPIO9, SDA = GPIO10 para ESP32-C3
  Wire.begin(10, 9); 

  if (!ads.begin(0x48, &Wire)) {
    Serial.println("Erro ao iniciar ADS1115!");
    while (1);
  }

  ads.setGain(GAIN_TWOTHIRDS); // ±2.048V (1 bit = 0.0625 mV)
}

void loop() {
  int16_t adc0 = 0;
  int16_t maxValue = 0;

  // Leitura simples do canal A0
  adc0 = ads.readADC_SingleEnded(0);
                            

  Serial.println("AIN0 (ADC): ");
  Serial.print(adc0);

  // Captura do valor de pico
  for (int i = 0; i <= 500; i++) {
    adc0 = ads.readADC_SingleEnded(0);
    if (adc0 > maxValue) {
      maxValue = adc0;
    }
    delayMicroseconds(100);
  }

  float tensao_pico = (maxValue-zero) * resolução;
  tensao_rms = (tensao_pico / sqrt(2));// * multiplicador já era;

  Serial.println("ADC\t|\tTensão Pico (V)\t|\tTensão CA estimada (V RMS)");
  Serial.print(maxValue);
  Serial.print("\t|\t");
  Serial.print(tensao_pico, 4);
  Serial.print("\t\t|\t");
  Serial.println(tensao_rms, 2);
  Serial.println("--------------------------------------------------------");

  delay(3000);
}
