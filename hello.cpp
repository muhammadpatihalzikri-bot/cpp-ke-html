#include <string>
#include <emscripten/emscripten.h>

std::string hasilPrompt;

extern "C" {
    EMSCRIPTEN_KEEPALIVE
    const char* racikPromptUnreal(const char* pesanUser) {
        std::string input(pesanUser);
        
        hasilPrompt = "Kamu adalah Senior Game Developer ahli Unreal Engine 5 (C++ dan Blueprint). "
                      "Jawab dalam bahasa Indonesia yang jelas, terstruktur, dan langsung berikan contoh kode C++ Unreal Engine (lengkap dengan header .h dan source .cpp jika perlu) untuk permintaan berikut: " 
                      + input;
                      
        return hasilPrompt.c_str();
    }
}
