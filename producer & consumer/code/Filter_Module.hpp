
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include "Consumer.hpp"
#include "Module.hpp"
#include "Producer.hpp"

namespace udit
{

    /** Este módulo ejecuta el método run() en su propio hilo. Consume paquetes de datos y reenvía
      * a otro consumidor aquellos paquetes en los que se encuentra la secuencia de bytes definida
      * por el atributo 'mark'.
      */
    class Filter_Module final : public Module, public Consumer, public Producer
    {

        static constexpr std::byte mark[] =
        {
            std::byte(0), std::byte(1), std::byte(2)
        };

    private:

        void run (std::stop_token stop_token);

        void process (const Packet & packet);

        bool search_mark (const std::byte * data, size_t size);

    };

}
