
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <cassert>
#include <cstdlib>
#include <iostream>

#include "Consumer.hpp"
#include "Generator_Module.hpp"
#include "Module_Factory.hpp"

namespace udit
{

    /** Especialización de Module_Factory::create() que crea instancias de Generator_Module.
      */
    template<>
    std::unique_ptr< Module > Module_Factory::create< Generator_Module > ()
    {
        return std::make_unique< Generator_Module > ();
    }

    void Generator_Module::run (std::stop_token stop_token)
    {
        assert(has_a_target ());

        Packet packet;
        size_t packet_counter = 0;

        while (not stop_token.stop_requested ())
        {
            fill (packet);

            target->handle (packet.data (), packet.size ());

            ++packet_counter;
        }

        std::cout << "The Generator_Module sent " << packet_counter << " packets." << std::endl;
    }

    void Generator_Module::fill (Packet & packet)
    {
        // Se establece un tamaño aleatorio para el paquete entre 1 y su capacidad máxima:

        packet.reset (1 + rand () % (packet.capacity () - 1));

        // Se llena el paquete con bytes aleatorios:

        // El rendimiento se podría mejorar sustancialmente usando un generador Xorshift de 64bits, lo que permitiría
        // escribir 8 bytes por iteración con una sola asignación (de 64 bits, haciendo el casting apropiado). Sin
        // embargo, cuando se hizo una prueba, el algoritmo Xorshift genera una distribución de bytes tan aleatoria
        // que no se da la secuencia de bytes {0,1,2} que busca Filter_Module.
        // Un punto intermedio sería usar los 2-4 bytes aleatorios que genera la función rand().

        for (std::byte * iterator = packet.data (), * end = iterator + packet.size (); iterator != end; ++iterator)
        {
            *iterator = static_cast< std::byte >(rand());
        }
    }

}
