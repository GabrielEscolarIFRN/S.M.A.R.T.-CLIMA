#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;

double correnteRMS = 0;
float valor_bit = 0.0001875; // volts por bit (GAIN_TWOTHIRDS)
float resolucao = 0.00212;   // V/A para ACS712 20A
float offset_bits = 13283;   // ~2,5V em bits

void setup() {
  delay(2000);
  Serial.begin(115200);

  // SCL = GPIO9, SDA = GPIO10 para ESP32-C3
  Wire.begin(10, 9); 

  if (!ads.begin(0x48, &Wire)) {
    Serial.println("Erro ao iniciar ADS1115!");
    while (1);
  }

  ads.setGain(GAIN_TWOTHIRDS);
}

void loop() {
  int16_t adc1 = 0;
  int16_t maxValue = 0;//-32768;

  // Leitura inicial (valor bruto) antes de capturar pico
  adc1 = ads.readADC_SingleEnded(1); // lê canal A0 em bits
  Serial.print("AIN1 (bits): ");
  Serial.println(adc1);

  // Captura do valor de pico
  for (int i = 0; i <= 500; i++) {
    adc1 = ads.readADC_SingleEnded(1);
    if (adc1 > maxValue) {
      maxValue = adc1;
    }
    delayMicroseconds(100); // tempo pequeno entre amostras
  }


  correnteRMS = (maxValue - offset_bits) * resolucao;

  Serial.println("ADC bits (pico)\tCorrente RMS (A)");
  Serial.print(maxValue);
  Serial.print("\t\t");
  Serial.println(correnteRMS, 3);
  Serial.println("---------------------------------------------------");

  delay(3000);
}