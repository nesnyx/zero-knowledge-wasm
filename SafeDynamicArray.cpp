#include <iostream>
#include <chrono>    // Untuk mengukur waktu eksekusi
#include <stdexcept> // Untuk exception handling (safety)
#include "SafeDynamicArray.h"

int main()
{
    size_t KELOMPOK_DATA = 10000000; // 10 Juta elemen
    std::cout << "--- Memulai Project Belajar C++ Memory & Speed ---\n\n";

    // ==========================================
    // BENCHMARK & EXECUTION TIME
    // ==========================================

    // Mencatat waktu mulai
    auto start_time = std::chrono::high_resolution_clock::now();

    try
    {
        // Membuat objek array aman di dalam scope
        SafeIntArray arr(KELOMPOK_DATA);

        // Mengisi data ke dalam array menggunakan safe access
        for (size_t i = 0; i < arr.size(); ++i)
        {
            arr.at(i) = i * 2;
        }

        std::cout << "\n[Sukses] Berhasil mengisi " << KELOMPOK_DATA << " data.\n";

        // Sengaja memicu error untuk tes safety (Uncomment baris di bawah untuk mencoba)
        // arr.at(KELOMPOK_DATA + 5) = 99;
    }
    catch (const std::out_of_range &e)
    {
        std::cerr << "\n[SAFETY TRIGGERED] " << e.what() << "\n";
    }

    // Mencatat waktu selesai
    auto end_time = std::chrono::high_resolution_clock::now();

    // Menghitung durasi eksekusi
    std::chrono::duration<double, std::milli> duration = end_time - start_time;

    std::cout << "\n--- Hasil Benchmark ---" << std::endl;
    std::cout << "Waktu Eksekusi Total: " << duration.count() << " ms (" << duration.count() / 1000.0 << " detik)\n";
    std::cout << "------------------------------------\n";

    return 0;
}