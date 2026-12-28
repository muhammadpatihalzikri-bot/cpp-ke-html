#include <emscripten/emscripten.h>

extern "C" {
    EMSCRIPTEN_KEEPALIVE
    int hitung(int angka) {
        return angka * 2;
    }
}
