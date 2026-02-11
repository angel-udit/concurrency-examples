
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include "Packet.hpp"

namespace udit
{

    /** Clase base de Producer y Consumer.
      * Sólo contiene definiciones de tipos de datos. Hay que tener cuidado con la herencia en rombo.
      */
    class Packet_Stream
    {
    public:

        static constexpr size_t maximum_packet_size = 100;

        using  Packet = udit::Packet< maximum_packet_size >;

    };

}
