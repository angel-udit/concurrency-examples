
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>

namespace udit
{

    /** Esta clase representa un paquete de datos contenido como un array de bytes.
      * Los paquetes tienen cierta capacidad máxima y la memoria está prealojada para mejorar el
      * rendimiento. Sin embargo, dicha capacidad puede usarse parcialmente.
      */
    template< size_t CAPACITY >
    class Packet
    {
        using byte = std::byte;

        size_t bytes_used;
        byte   bytes[CAPACITY];

    public:

        Packet()
        {
            reset (0);
        }

        Packet(size_t size)
        {
            reset (size);
        }

        Packet(const byte * data, size_t size)
        {
            reset (data, size);
        }

        Packet(const Packet & other)
        {
            *this = other;
        }

        constexpr size_t capacity () const
        {
            return CAPACITY;
        }

        size_t size () const
        {
            return bytes_used;
        }

        byte * data ()
        {
            return bytes;
        }

        const byte * data () const
        {
            return bytes;
        }

        void reset (size_t new_size)
        {
            assert(new_size <= CAPACITY);

            bytes_used = new_size;
        }

        void reset (const byte * data, size_t new_size)
        {
            assert(new_size <= CAPACITY);

            std::copy_n (data, bytes_used = new_size, this->bytes);
        }

        Packet & operator = (const Packet & other)
        {
            std::copy_n (other.bytes, this->bytes_used = other.bytes_used, this->bytes);

            return *this;
        }
    };

}
