#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN); // Inisialisasi modul MFRC522
Servo myServo;                 // Inisialisasi motor servo

void setup() {
  Serial.begin(9600);
  SPI.begin();      // Inisialisasi bus SPI
  rfid.PCD_Init();  // Inisialisasi modul MFRC522
  myServo.attach(7);// Menghubungkan servo ke pin digital 7
  myServo.write(0); // Posisi awal pintu terkunci (0 derajat)
  
  Serial.println("Sistem Siap. Silakan tempelkan kartu RFID...");
}

void loop() {
  // Memeriksa apakah ada kartu baru yang mendekat
  if (!rfid.PICC_IsNewCardPresent()) return;

  // Membaca serial kartu
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID Kartu Anda: ");
  String content = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
    content.concat(String(rfid.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(rfid.uid.uidByte[i], HEX));
  }
  Serial.println();
  content.toUpperCase();

  // ATUR UID KARTU ANDA DI SINI:
  // Contoh format UID setelah terbaca di Serial Monitor, misal: " A1 B2 C3 D4"
  if (content.substring(1) == "XX XX XX XX") { 
    Serial.println("Akses Diterima! Pintu Terbuka.");
    myServo.write(90); // Putar servo 90 derajat (buka pintu)
    delay(3000);       // Tunggu selama 3 detik
    myServo.write(0);  // Kembalikan ke posisi terkunci
    Serial.println("Pintu Tertutup Kembali.");
  } else {
    Serial.println("Akses Ditolak! Kartu tidak terdaftar.");
  }
  
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}