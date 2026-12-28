#include <cmath>
#include <cstdlib>
#include <emscripten/emscripten.h>

// Data dikirim ke HTML:
// [0..15]  = 8 titik 2D kubus musuh (AI)
// [16..31] = 8 titik 2D pesawat pemain
// [32]     = Skor saat ini
// [33]     = Status Game Over (0 = main, 1 = kalah)
float dataRender[34];

float pemainX = 0.0f;
float musuhX = 0.0f, musuhZ = 18.0f;
float kecepatanMusuh = 0.22f;
float rotasiMusuh = 0.0f;
int skor = 0;
int gameOver = 0;

// Proyeksi titik 3D ke layar 2D
void proyeksi3D(float x, float y, float z, float lebar, float tinggi, float& outX, float& outY) {
    float jarakKamera = 4.0f;
    float pembagi = z + jarakKamera;
    if (pembagi < 0.2f) pembagi = 0.2f;
    float skala = 320.0f / pembagi;
    outX = (x * skala) + (lebar / 2.0f);
    outY = (y * skala) + (tinggi / 2.0f);
}

// Menghitung 8 sudut kubus 3D
void hitungKubus(float cx, float cy, float cz, float ukuran, float sudut, float lebar, float tinggi, int offsetIndex) {
    float c = cos(sudut), s = sin(sudut);
    float titik[8][3] = {
        {-ukuran, -ukuran, -ukuran}, {ukuran, -ukuran, -ukuran}, {ukuran, ukuran, -ukuran}, {-ukuran, ukuran, -ukuran},
        {-ukuran, -ukuran,  ukuran}, {ukuran, -ukuran,  ukuran}, {ukuran, ukuran,  ukuran}, {-ukuran, ukuran,  ukuran}
    };

    for (int i = 0; i < 8; i++) {
        float rx = titik[i][0] * c - titik[i][2] * s;
        float rz = titik[i][2] * c + titik[i][0] * s;
        proyeksi3D(cx + rx, cy + titik[i][1], cz + rz, lebar, tinggi,
                   dataRender[offsetIndex + i * 2], dataRender[offsetIndex + i * 2 + 1]);
    }
}

extern "C" {
    // Fungsi reset saat game diulang
    EMSCRIPTEN_KEEPALIVE
    void resetGame() {
        pemainX = 0.0f;
        musuhX = 0.0f;
        musuhZ = 18.0f;
        kecepatanMusuh = 0.22f;
        skor = 0;
        gameOver = 0;
    }

    // Fungsi utama game loop (60x per detik)
    EMSCRIPTEN_KEEPALIVE
    float* update3D(float targetPemainX, float lebarLayar, float tinggiLayar) {
        if (gameOver == 0) {
            // Gerakan halus pesawat pemain mengikuti jari
            pemainX += (targetPemainX - pemainX) * 0.2f;
            if (pemainX < -3.5f) pemainX = -3.5f;
            if (pemainX > 3.5f) pemainX = 3.5f;

            // --- LOGIKA AI MUSUH (Mengejar Posisi Pemain) ---
            float kecerdasanAI = 0.035f + (skor * 0.002f); // AI makin pintar seiring skor naik
            if (kecerdasanAI > 0.09f) kecerdasanAI = 0.09f;

            if (musuhX < pemainX) musuhX += kecerdasanAI;
            if (musuhX > pemainX) musuhX -= kecerdasanAI;

            // Musuh bergerak maju ke arah kamera
            musuhZ -= kecepatanMusuh;
            rotasiMusuh += 0.06f;

            // Deteksi Tabrakan 3D (Collision Detection)
            if (musuhZ < 1.2f && musuhZ > -1.2f) {
                if (fabs(musuhX - pemainX) < 1.15f) {
                    gameOver = 1;
                }
            }

            // Jika musuh berhasil dilewati
            if (musuhZ < -2.0f) {
                skor++;
                musuhZ = 18.0f;
                musuhX = ((rand() % 60) - 30) / 10.0f; // Muncul di posisi acak baru
                kecepatanMusuh += 0.015f; // Game makin cepat
            }
        }

        // Hitung posisi 3D Musuh (Index 0..15) dan Pemain (Index 16..31)
        hitungKubus(musuhX, 0.4f, musuhZ, 0.7f, rotasiMusuh, lebarLayar, tinggiLayar, 0);
        hitungKubus(pemainX, 0.8f, 0.0f, 0.55f, 0.0f, lebarLayar, tinggiLayar, 16);

        dataRender[32] = (float)skor;
        dataRender[33] = (float)gameOver;
        return dataRender;
    }
}
