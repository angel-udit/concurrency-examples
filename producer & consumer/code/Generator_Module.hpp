
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include "Module.hpp"
#include "Producer.hpp"

namespace udit
{

    /** Este módulo ejecuta el método run() en su propio hilo. Crea paquetes de datos de un tamaño
      * aleatorio (entre 1 y 100 bytes), los llena con datos aleatorios y los envía a un consumidor.
      */
    class Generator_Module final : public Module, public Producer
    {
    private:

        void run (std::stop_token stop_token);

        void fill (Packet & packet);

    };

}
