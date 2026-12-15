/*
 * Video YouTube (Short): https://www.youtube.com/shorts/RiCJb21w0Z8
 * Channel: Sagalana — https://www.youtube.com/@sagalana8347
 */

// PengusirKucingMejaMakan — Pengusir kucing dari meja makan, otomatis
// (ESP32 + sensor gerak PIR HC-SR501 + relay + pompa mini submersible 5V)
// ---------------------------------------------------------------------------
// Kucing naik ke meja makan? Sensor PIR mendeteksi gerakan, ESP32
// menghidupkan pompa mini lewat relay selama waktu semprot yang sudah
// diatur, dan air menyemprot dari nozzle ke arah meja. Kucing kabur,
// meja tetap bersih, tanpa perlu diusir pakai tangan atau dimarahi.
// Setelah semprot, alat masuk masa jeda (cooldown) supaya tidak
// menyemprot terus-menerus kalau kucing masih mondar-mandir. LED hijau
// menyala selama pompa menyemprot, jadi pengguna tahu alat sedang aktif.
//
// Cara pakai:
//   - Letakkan sensor PIR menghadap meja makan (jangkauan sampai 7 m,
//     sudut sekitar 110 derajat). Atur sensitivitas lewat trimpot di
//     modul HC-SR501.
//   - Putar trimpot DELAY modul ke MINIMUM (sekitar 3 detik) supaya
//     waktu semprot dan jeda diatur penuh oleh sketch ini, bukan modul.
//   - Isi tandon dengan air bersih, celupkan pompa mini, arahkan nozzle
//     ke permukaan meja. Pakai air bersih saja, jangan cairan lain.
//   - Modul PIR butuh pemanasan sekitar 30-60 detik setelah dinyalakan
//     sebelum hasil deteksinya stabil — tunggu dulu sebelum menguji.
//   - Perintah Serial Monitor (115200 baud):
//       ketik 't' lalu <Enter>  ->  uji semprot sekali (tanpa kucing)
//       ketik 's' lalu <Enter>  ->  tampilkan status dan jumlah semprotan
//
// Wiring (lihat schematic.png):
//   Sensor gerak PIR HC-SR501 (output digital, aktif HIGH)
//       OUT -> GPIO15, VCC -> 5V (VIN), GND -> GND
//       Modul dicatu 5V (rentang kerja 4,5-12V); output-nya tetap
//       logika 3,3V yang aman untuk GPIO ESP32.
//   Relay 1 channel (aktif LOW)
//       IN  -> GPIO26, VCC -> 5V (VIN), GND -> GND
//   Pompa mini submersible 5V
//       kabel merah (+) -> 5V (VIN), kabel hitam (-) -> relay NO
//       Relay COM -> GND. Arus pompa lewat relay, bukan lewat pin ESP32.
//   LED hijau (seri resistor 220 ohm)
//       anoda -> GPIO33, katoda -> GND
//   ESP32 dicatu USB 5V; pompa 5V diambil dari pin VIN (satu sumber 5V
//   yang sama, tapi arusnya lewat relay, bukan lewat regulator ESP32).
//
// Library yang dipakai: TIDAK ADA (hanya fungsi bawaan Arduino/ESP32).
// ---------------------------------------------------------------------------

// ------------------------- Konfigurasi -------------------------------------
// Pin sensor dan aktuator.
constexpr uint8_t PIN_SENSOR_PIR = 15;  // OUT PIR HC-SR501, aktif HIGH (ada gerakan)
constexpr uint8_t PIN_RELAY      = 26;  // IN relay, aktif LOW
constexpr uint8_t PIN_LED        = 33;  // LED hijau, aktif HIGH

// Waktu dan ambang.
constexpr uint32_t WAKTU_SEMPROT_MS = 1500;  // pompa jalan tiap semprotan
constexpr uint32_t WAKTU_JEDA_MS    = 5000;  // jeda antar semprotan (cooldown)
constexpr uint32_t INTERVAL_CEK_MS  = 100;   // baca sensor tiap 100 ms
constexpr uint32_t BAUD_SERIAL      = 115200;

// ------------------------- Status ------------------------------------------
// State pompa: false = diam, true = sedang menyemprot.
bool sedangMenyemprot = false;
uint32_t waktuSemprotMulai = 0;  // millis() saat semprotan dimulai
uint32_t waktuSemprotAkhir = 0;  // millis() saat semprotan terakhir selesai
uint32_t waktuCekTerakhir  = 0;  // millis() baca sensor terakhir
uint32_t jumlahSemprotan   = 0;  // penghitung semprotan sejak alat dinyalakan

// ------------------------- Fungsi ------------------------------------------
// Mulai semprotan: relay ON (LOW), LED hijau ON.
void mulaiSemprot() {
  digitalWrite(PIN_RELAY, LOW);
  digitalWrite(PIN_LED, HIGH);
  sedangMenyemprot = true;
  waktuSemprotMulai = millis();
  jumlahSemprotan++;
  Serial.print("Semprot #");
  Serial.print(jumlahSemprotan);
  Serial.println(" — kucing terdeteksi, air keluar...");
}

// Akhiri semprotan: relay OFF (HIGH), LED hijau OFF, catat waktu selesai.
void akhiriSemprot() {
  digitalWrite(PIN_RELAY, HIGH);
  digitalWrite(PIN_LED, LOW);
  sedangMenyemprot = false;
  waktuSemprotAkhir = millis();
  Serial.println("Semprot selesai.");
}

// Tampilkan status alat dan jumlah semprotan di Serial Monitor.
void tampilkanStatus() {
  Serial.println("--- Status pengusir kucing ---");
  Serial.print("Sensor PIR (GPIO15): ");
  Serial.println(digitalRead(PIN_SENSOR_PIR) == HIGH
                     ? "gerakan terdeteksi"
                     : "tidak ada gerakan");
  Serial.print("Pompa: ");
  Serial.println(sedangMenyemprot ? "menyemprot" : "diam");
  Serial.print("Jumlah semprotan: ");
  Serial.println(jumlahSemprotan);
  Serial.print("Waktu semprot: ");
  Serial.print(WAKTU_SEMPROT_MS);
  Serial.println(" ms");
  Serial.print("Waktu jeda: ");
  Serial.print(WAKTU_JEDA_MS);
  Serial.println(" ms");
}

// Tangani satu perintah dari Serial Monitor ('t' = uji, 's' = status).
void tanganiPerintahSerial(char perintah) {
  switch (perintah) {
    case 't':
    case 'T':
      if (!sedangMenyemprot) {
        Serial.println("Uji semprot dari Serial.");
        mulaiSemprot();
      } else {
        Serial.println("Pompa sedang menyemprot, tunggu selesai.");
      }
      break;
    case 's':
    case 'S':
      tampilkanStatus();
      break;
    default:
      Serial.println("Perintah tidak dikenal. 't' = uji semprot, 's' = status.");
      break;
  }
}

// ------------------------- Setup -------------------------------------------
void setup() {
  Serial.begin(BAUD_SERIAL);
  pinMode(PIN_SENSOR_PIR, INPUT);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  // Relay OFF saat awal (aktif LOW, jadi HIGH = mati).
  digitalWrite(PIN_RELAY, HIGH);
  digitalWrite(PIN_LED, LOW);
  Serial.println("Pengusir kucing meja makan siap.");
  Serial.println("PIR butuh pemanasan 30-60 detik sebelum stabil.");
}

// ------------------------- Loop --------------------------------------------
void loop() {
  uint32_t sekarang = millis();

  // Akhiri semprotan kalau waktunya sudah habis.
  if (sedangMenyemprot && sekarang - waktuSemprotMulai >= WAKTU_SEMPROT_MS) {
    akhiriSemprot();
  }

  // Baca sensor tiap INTERVAL_CEK_MS.
  if (sekarang - waktuCekTerakhir >= INTERVAL_CEK_MS) {
    waktuCekTerakhir = sekarang;
    bool adaGerakan = digitalRead(PIN_SENSOR_PIR) == HIGH;
    bool jedaLewat = (sekarang - waktuSemprotAkhir >= WAKTU_JEDA_MS)
                     || (jumlahSemprotan == 0);
    if (adaGerakan && !sedangMenyemprot && jedaLewat) {
      mulaiSemprot();
    }
  }

  // Tangani perintah dari Serial Monitor.
  if (Serial.available() > 0) {
    tanganiPerintahSerial((char)Serial.read());
  }
}
