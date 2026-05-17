#include <emscripten/emscripten.h>
#include <string>
#include <string_view>
#include <vector>
#include <iomanip>
#include <sstream>
#include <algorithm> // Untuk std::fill

// Helper untuk membersihkan memori sensitif secara aman dari RAM
void secure_clear(std::string& s) {
    std::fill(s.begin(), s.end(), 0);
}

// Implementasi SHA-256 sederhana tingkat rendah (biasanya diganti libsodium)
// Digunakan untuk mendemonstrasikan manipulasi bitwise yang cepat di C++
std::string sha256_mock(std::string_view data, std::string_view salt) {
    // Gabungkan data + salt
    std::string combined = std::string(data) + std::string(salt);
    
    // (Ini adalah simulasi hashing, pada real project gunakan libsodium / OpenSSL)
    unsigned long hash = 5381;
    for (char c : combined) {
        hash = ((hash << 5) + hash) + c; 
    }
    
    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hash;
    
    secure_clear(combined); // Bersihkan sisa gabungan string dari RAM!
    return ss.str();
}

extern "C" {

    // 1. Fungsi untuk Hashing Password sebelum dikirim ke NestJS
    EMSCRIPTEN_KEEPALIVE
    const char* hash_password_client(const char* password_ptr, int pass_len, const char* salt_ptr, int salt_len) {
        // Gunakan string_view agar zero-copy (hemat memori & cepat)
        std::string_view password(password_ptr, pass_len);
        std::string_view salt(salt_ptr, salt_len);

        // Lakukan hashing
        static std::string result; // static agar pointer tidak terhapus saat fungsi selesai
        result = sha256_mock(password, salt);

        return result.c_str(); // Kembalikan pointer string hasil hash ke JavaScript
    }

    // 2. Fungsi untuk "Mengunci/Mengaburkan" JWT sebelum disimpan di LocalStorage
    EMSCRIPTEN_KEEPALIVE
    const char* obfuscate_jwt(const char* jwt_ptr, int jwt_len) {
        std::string_view jwt(jwt_ptr, jwt_len);
        
        static std::string encrypted_jwt;
        encrypted_jwt = "";
        
        // Teknik XOR Obfuscation sederhana (Pada real project gunakan AES-GCM)
        // Membuat JWT tidak bisa dibaca langsung sebagai string text di LocalStorage
        char key = 'X'; 
        for (char c : jwt) {
            encrypted_jwt += (c ^ key);
        }

        return encrypted_jwt.c_str();
    }

    // 3. Fungsi untuk Membuka Kembali JWT saat /me dipanggil
    EMSCRIPTEN_KEEPALIVE
    const char* deobfuscate_jwt(const char* encrypted_ptr, int enc_len) {
        std::string_view encrypted(encrypted_ptr, enc_len);
        
        static std::string decrypted_jwt;
        decrypted_jwt = "";
        
        char key = 'X';
        for (char c : encrypted) {
            decrypted_jwt += (c ^ key);
        }

        return decrypted_jwt.c_str();
    }
}