
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <chrono>
#include <set>

#include "Consumer.hpp"
#include "Module.hpp"

#include <iostream>

namespace udit
{

    /** Este módulo ejecuta el método run() en su propio hilo. Registra todos los paquetes que le
      * llegan y escribe en la salida estándar los metadatos de los paquetes registrados.
      */
    class Registry_Module final : public Module, public Consumer
    {

        using Timestamp = std::chrono::time_point< std::chrono::system_clock >;

        struct Record
        {
            Packet    packet;
            Timestamp timestamp;
        };

        struct Timestamp_Comparator
        {
            bool operator () (const Record & a, const Record & b) const
            {
                return a.timestamp < b.timestamp;
            }
        };

        using Registry = std::multiset< Record, Timestamp_Comparator >;

    private:

        Registry registry;

    private:

        void run (std::stop_token stop_token);

        void process (const Packet & packet);

        void dump_registry ();
    };

}
