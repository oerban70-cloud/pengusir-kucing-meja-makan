# Pengusir Kucing Meja Makan — ESP32 + Sensor PIR + Relay + Pompa Mini

Kucing naik ke meja makan terus? Alat kecil ini menjaga mejamu tanpa perlu
dimarahi: sensor gerak PIR mendeteksi kucing yang melompat naik, ESP32
menghidupkan pompa mini lewat relay selama 1,5 detik, dan air menyemprot
dari nozzle ke arah meja. Kucing kabur sendiri, meja tetap bersih.
Setelah semprot, alat masuk masa jeda 5 detik supaya tidak menyemprot
terus-menerus kalau kucing masih mondar-mandir. LED hijau menyala selama
pompa menyemprot.

Video penjelasan (60 detik): https://www.youtube.com/shorts/RiCJb21w0Z8

## Yang dipakai

- ESP32 DevKit (WiFi + Bluetooth)
- Sensor gerak PIR HC-SR501 (output digital, aktif HIGH)
- Modul relay 1 channel, aktif LOW
- Pompa mini submersible 5V + selang kecil + nozzle semprot
- LED hijau + resistor 220 ohm
- Tandon air bersih (botol atau wadah kecil)
- Kabel jumper, breadboard atau PCB

## Wiring

| Dari | Ke | Keterangan |
| --- | --- | --- |
| Sensor PIR OUT | GPIO15 | Output digital, aktif HIGH (ada gerakan) |
| Sensor PIR VCC | 5V (VIN) | Catu 5V, rentang kerja modul 4,5–12V |
| Sensor PIR GND | GND | Ground bersama |
| Relay IN | GPIO26 | Aktif LOW |
| Relay VCC | 5V (VIN) | Catu relay dari pin VIN |
| Relay GND | GND | Ground bersama |
| Pompa mini (+) merah | 5V (VIN) | Langsung dari pin VIN |
| Pompa mini (−) hitam | Relay NO | Arus pompa lewat relay |
| Relay COM | GND | Menutup rangkaian pompa saat relay ON |
| LED hijau anoda | GPIO33 | Seri resistor 220 ohm |
| LED hijau katoda | GND | Ground bersama |
| ESP32 | USB 5V | Catu utama |

Perhatian: pompa 5V dicatu dari pin VIN, arusnya lewat relay — jangan
pernah mencatu pompa dari pin GPIO ESP32. Output PIR tetap logika 3,3V
walau modul dicatu 5V, jadi aman untuk GPIO ESP32.

## Cara kerja

Sensor PIR HC-SR501 mengawasi area meja makan (jangkauan sampai 7 m,
sudut sekitar 110 derajat). Begitu ada gerakan — kucing melompat naik —
output sensor naik ke HIGH. ESP32 membaca sensor tiap 100 ms; kalau ada
gerakan dan masa jeda sudah lewat, GPIO26 ditarik LOW, relay aktif, dan
pompa menyemprot air selama 1,5 detik. Setelah itu relay mati, LED padam,
dan alat menunggu 5 detik sebelum bisa menyemprot lagi. Semprotan
berikutnya hanya terjadi kalau gerakan masih atau kembali terdeteksi.

## Konfigurasi

Semua pengaturan ada di bagian atas sketch
`PengusirKucingMejaMakan/PengusirKucingMejaMakan.ino`:

- `PIN_SENSOR_PIR = 15` — pin OUT sensor PIR (aktif HIGH)
- `PIN_RELAY = 26` — pin IN relay (aktif LOW)
- `PIN_LED = 33` — pin LED hijau
- `WAKTU_SEMPROT_MS = 1500` — lama pompa jalan tiap semprotan
- `WAKTU_JEDA_MS = 5000` — jeda antar semprotan (cooldown)
- `INTERVAL_CEK_MS = 100` — interval baca sensor

Perintah Serial Monitor (115200 baud):

- ketik `t` lalu Enter — uji semprot sekali tanpa kucing
- ketik `s` lalu Enter — tampilkan status dan jumlah semprotan

## Tips pemakaian

- Putar trimpot DELAY di modul HC-SR501 ke MINIMUM (sekitar 3 detik)
  supaya waktu semprot dan jeda diatur penuh oleh sketch, bukan modul.
- Modul PIR butuh pemanasan 30–60 detik setelah dinyalakan sebelum hasil
  deteksinya stabil — tunggu dulu sebelum menguji.
- Atur sensitivitas lewat trimpot di modul sampai LED modul menyala saat
  ada gerakan di area meja.
- Letakkan sensor menghadap meja makan, dan arahkan nozzle ke permukaan
  meja — bukan ke arah sensor, supaya tetesan air tidak menempel di lensa.
- Pakai air bersih saja. Jangan isi tandon dengan cairan lain.

## Verifikasi compile

Sketch terverifikasi compile 10 Des 2026 dengan arduino-cli 1.6.0,
ESP32 core 4.0.0:

- Sketch memakai 292.685 byte (22%) dari program storage (maksimum
  1.310.720 byte)
- Variabel global memakai 23.224 byte (7%) dari dynamic memory
  (maksimum 327.680 byte)
- Tidak ada library eksternal — hanya fungsi bawaan Arduino/ESP32

## Skema

![Skema pengusir kucing meja makan](schematic.png)

## Lisensi

MIT — lihat file `LICENSE`.
