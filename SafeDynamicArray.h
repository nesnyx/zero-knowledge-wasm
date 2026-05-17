#pragma once
#include <iostream>
#include <memory>
class SafeIntArray
{
private:
    // UPDATE TERBARU: Tidak pakai int* lagi, tapi std::unique_ptr
    std::unique_ptr<int[]> m_data; // Raw pointer untuk menampung array di Heap memori
    size_t m_size;                 // Ukuran array saat ini

public:
    // 1. Constructor: Alokasi memori aman
    SafeIntArray(size_t size) : m_size(size)
    {
        // UPDATE TERBARU: Alokasi menggunakan std::make_unique (Sangat aman & efisien)
        m_data = std::make_unique<int[]>(m_size);
        std::cout << "[Modern] Memori dialokasikan otomatis oleh unique_ptr.\n";
    }

    // 2. Destructor: Mencegah Memory Leak (Safety Utama!)
    ~SafeIntArray()
    {
        std::cout << "[Modern] Objek hancur, unique_ptr otomatis membersihkan Heap.\n";
    }

    int &at(size_t index)
    {
        if (index >= m_size)
        {
            throw std::out_of_range("Index di luar batas!");
        }
        return m_data[index]; // Mengakses unique_ptr array sama seperti array biasa
    }

    size_t size() const { return m_size; }
};
