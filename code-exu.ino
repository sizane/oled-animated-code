#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "exu-anima.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Pin I2C bawaan untuk ESP32 DevKit V1
#define SDA_PIN 21
#define SCL_PIN 22

#define OLED_RESET -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


// Variabel pelacak frame animasi
int current_frame = 0;

void setup() {
  // Kecepatan Serial standar ESP32
  Serial.begin(115200); 

	Wire.setClock(400000);
  // Inisialisasi pin I2C khusus ESP32
  Wire.begin(SDA_PIN, SCL_PIN);

  // Inisialisasi layar OLED pada alamat I2C 0x3C
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Berhenti di sini jika layar tidak terdeteksi
  }

  // Bersihkan buffer dari logo bawaan
  display.clearDisplay(); 
}

void loop() {
  // 1. Bersihkan layar di memori mikrokontroler
  display.clearDisplay(); 

  // 2. Tulis gambar frame saat ini ke dalam memori mikrokontroler dengan warna putih
  display.drawBitmap(0, 0, epd_bitmap_allArray[current_frame], 128, 64, BLACK, WHITE);
  // 3. Tampilkan gambar dari memori ke layar OLED fisik
  display.display(); 

  // 4. Ubah ke frame berikutnya
  current_frame = current_frame + 1;
  if(current_frame >= frame_count) {
    current_frame = 0; // Kembali ke frame awal jika sudah di akhir
  }

  // 5. Beri jeda agar mata bisa melihat animasinya (bisa diubah sesuai selera)
  delay(100); 
}