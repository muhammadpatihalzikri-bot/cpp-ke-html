#include <cmath>
#include <emscripten/emscripten.h>

struct Titik3D { float x, y, z; };

// 8 sudut kubus 3D
Titik3D kubus[8] = {
    {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
    {-1, -1,  1}, {1, -1,  1}, {1, 1,  1}, {-1, 1,  1}
};

float hasilLayar[16]; // Menyimpan 8 pasang koordinat (x, y) 2D
float sudutX = 0.0f, sudutY = 0.0f;

extern "C" {
    // Dipanggil setiap frame untuk memutar dan memproyeksikan 3D ke 2D
    EMSCRIPTEN_KEEPALIVE
    float* update3D(float tambahX, float tambahY, float lebarLayar, float tinggiLayar) {
        sudutX += tambahX;
        sudutY += tambahY;

        float cosX = cos(sudutX), sinX = sin(sudutX);
        float cosY = cos(sudutY), sinY = sin(sudutY);

        for (int i = 0; i < 8; i++) {
            float x = kubus[i].x;
            float y = kubus[i].y;
            float z = kubus[i].z;

            // Rotasi sumbu Y
            float x1 = x * cosY - z * sinY;
            float z1 = z * cosY + x * sinY;

            // Rotasi sumbu X
            float y2 = y * cosX - z1 * sinX;
            float z2 = z1 * cosX + y * sinX;

            // Proyeksi Perspektif Kamera 3D
            float jarakKamera = 4.0f;
            float skala = 250.0f / (z2 + jarakKamera);

            hasilLayar[i * 2]     = (x1 * skala) + (lebarLayar / 2.0f);
            hasilLayar[i * 2 + 1] = (y2 * skala) + (tinggiLayar / 2.0f);
        }
        return hasilLayar;
    }
}
