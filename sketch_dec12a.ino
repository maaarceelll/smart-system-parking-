#include <Servo.h>

// --- PEMETAAN PIN ARDUINO UNO ---
#define TRIG_MASUK 4
#define ECHO_MASUK 5

#define TRIG_KELUAR 6
#define ECHO_KELUAR 7

#define PIN_SERVO         9
#define PIN_LED_HIJAU     10 // Masih ada slot kosong
#define PIN_LED_MERAH     11 // Parkiran penuh
#define PIN_BUZZER_MASUK  12 // Bunyi saat kendaraan masuk
#define PIN_BUZZER_KELUAR 13 // Bunyi saat kendaraan keluar

// --- PENGATURAN PARKIR, SERVO & BUZZER ---
const int   TOTAL_SLOT           = 2;
const float JARAK_DETEKSI_CM     = 12.0;
const int   SUDUT_TUTUP          = 0;
const int   SUDUT_BUKA           = 90;
const unsigned long DURASI_BUKA_MS   = 3000;
const unsigned long DURASI_BUZZER_MS = 250;
const unsigned long COOLDOWN_MS      = 2500;

Servo palangServo;

int jumlahTerparkir = 0;
bool palangTerbukaOtomatis = false;
unsigned long waktuBukaPalangMs = 0;

bool buzzerMasukAktif = false;
unsigned long waktuMulaiBuzzerMasuk = 0;

bool buzzerKeluarAktif = false;
unsigned long waktuMulaiBuzzerKeluar = 0;

unsigned long lastDeteksiMasukMs = 0;
unsigned long lastDeteksiKeluarMs = 0;
unsigned long lastLogMs = 0;
const unsigned long LOG_INTERVAL_MS = 1500;

float bacaJarakCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long durasi = pulseIn(echoPin, HIGH, 30000);
  if (durasi <= 0) {
    return -1.0;
  }
  return (durasi * 0.0343f) / 2.0f;
}

void bunyikanBuzzerMasuk() {
  digitalWrite(PIN_BUZZER_MASUK, HIGH);
  buzzerMasukAktif = true;
  waktuMulaiBuzzerMasuk = millis();
}

void bunyikanBuzzerKeluar() {
  digitalWrite(PIN_BUZZER_KELUAR, HIGH);
  buzzerKeluarAktif = true;
  waktuMulaiBuzzerKeluar = millis();
}

void bukaPalangOtomatis() {
  palangServo.write(SUDUT_BUKA);
  palangTerbukaOtomatis = true;
  waktuBukaPalangMs = millis();
  Serial.println(F("[PALANG] Terbuka otomatis ke 90 derajat"));
}

void tutupPalang() {
  palangServo.write(SUDUT_TUTUP);
  palangTerbukaOtomatis = false;
  Serial.println(F("[PALANG] Tertutup ke 0 derajat"));
}

void setPalangManual(const char* perintah) {
  if (strcasecmp(perintah, "OPEN") == 0) {
    palangTerbukaOtomatis = false;
    palangServo.write(SUDUT_BUKA);
    Serial.println(F("[PALANG] OPEN (Manual)"));
  } else if (strcasecmp(perintah, "CLOSE") == 0) {
    tutupPalang();
    Serial.println(F("[PALANG] CLOSE (Manual)"));
  } else if (strcasecmp(perintah, "TEST") == 0) {
    Serial.println(F("[PALANG] Menjalankan tes gerak servo..."));
    bukaPalangOtomatis();
  }
}

void updateIndikatorLED() {
  int slotKosong = TOTAL_SLOT - jumlahTerparkir;
  if (slotKosong > 0) {
    digitalWrite(PIN_LED_HIJAU, HIGH);
    digitalWrite(PIN_LED_MERAH, LOW);
  } else {
    digitalWrite(PIN_LED_HIJAU, LOW);
    digitalWrite(PIN_LED_MERAH, HIGH);
  }
}

void cekPerintahSerial() {
  if (!Serial.available()) return;
  String input = Serial.readStringUntil('\n');
  input.trim();
  if (input.length() > 0) {
    setPalangManual(input.c_str());
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(TRIG_MASUK, OUTPUT);
  pinMode(ECHO_MASUK, INPUT);
  pinMode(TRIG_KELUAR, OUTPUT);
  pinMode(ECHO_KELUAR, INPUT);

  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER_MASUK, OUTPUT);
  pinMode(PIN_BUZZER_KELUAR, OUTPUT);

  digitalWrite(PIN_BUZZER_MASUK, LOW);
  digitalWrite(PIN_BUZZER_KELUAR, LOW);

  palangServo.attach(PIN_SERVO);
  palangServo.write(SUDUT_TUTUP);
  updateIndikatorLED();

  Serial.println(F("Smart Parking Arduino Uno siap. Ketik TEST / OPEN / CLOSE di Serial Monitor."));
}

void loop() {
  unsigned long sekarang = millis();

  cekPerintahSerial();

  if (buzzerMasukAktif && (sekarang - waktuMulaiBuzzerMasuk >= DURASI_BUZZER_MS)) {
    digitalWrite(PIN_BUZZER_MASUK, LOW);
    buzzerMasukAktif = false;
  }
  if (buzzerKeluarAktif && (sekarang - waktuMulaiBuzzerKeluar >= DURASI_BUZZER_MS)) {
    digitalWrite(PIN_BUZZER_KELUAR, LOW);
    buzzerKeluarAktif = false;
  }

  if (palangTerbukaOtomatis && (sekarang - waktuBukaPalangMs >= DURASI_BUKA_MS)) {
    tutupPalang();
  }

  float jarakMasuk = bacaJarakCm(TRIG_MASUK, ECHO_MASUK);
  float jarakKeluar = bacaJarakCm(TRIG_KELUAR, ECHO_KELUAR);

  bool adaMasuk = (jarakMasuk > 0 && jarakMasuk <= JARAK_DETEKSI_CM);
  bool adaKeluar = (jarakKeluar > 0 && jarakKeluar <= JARAK_DETEKSI_CM);

  if (adaMasuk && (sekarang - lastDeteksiMasukMs >= COOLDOWN_MS)) {
    lastDeteksiMasukMs = sekarang;
    if (jumlahTerparkir < TOTAL_SLOT) {
      jumlahTerparkir++;
      updateIndikatorLED();
      bunyikanBuzzerMasuk();
      bukaPalangOtomatis();
      Serial.print(F("[MASUK] Terparkir: "));
      Serial.print(jumlahTerparkir);
      Serial.print(F("/"));
      Serial.println(TOTAL_SLOT);
    } else {
      Serial.println(F("[MASUK] Parkiran sudah PENUH!"));
    }
  }

  if (adaKeluar && (sekarang - lastDeteksiKeluarMs >= COOLDOWN_MS)) {
    lastDeteksiKeluarMs = sekarang;
    if (jumlahTerparkir > 0) {
      jumlahTerparkir--;
      updateIndikatorLED();
      bunyikanBuzzerKeluar();
      bukaPalangOtomatis();
      Serial.print(F("[KELUAR] Terparkir: "));
      Serial.print(jumlahTerparkir);
      Serial.print(F("/"));
      Serial.println(TOTAL_SLOT);
    } else {
      Serial.println(F("[KELUAR] Tidak ada kendaraan di dalam."));
    }
  }

  if (sekarang - lastLogMs >= LOG_INTERVAL_MS) {
    lastLogMs = sekarang;
    int slotKosong = TOTAL_SLOT - jumlahTerparkir;
    Serial.print(F("Masuk: "));
    Serial.print(jarakMasuk, 1);
    Serial.print(F(" cm | Keluar: "));
    Serial.print(jarakKeluar, 1);
    Serial.print(F(" cm | Terparkir: "));
    Serial.print(jumlahTerparkir);
    Serial.print(F("/"));
    Serial.print(TOTAL_SLOT);
    Serial.print(F(" | Kosong: "));
    Serial.println(slotKosong);
  }
}