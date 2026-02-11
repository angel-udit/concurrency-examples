
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include "Circular_Queue.hpp"
#include "Packet_Stream.hpp"

namespace udit
{

    /** Las clases que heredan de esta clase actúan como consumidoras de datos.
      * Los paquetes que se reciben en el método handle() se colocan directamente en una cola
      * hasta que se puedan procesar. La cola tiene un tamaño fijo que bloquea la llegada de
      * datos cuando se llena.
      */
    class Consumer : public Packet_Stream
    {
    protected:

        static constexpr size_t default_input_queue_size = 100;

        using  Packet_Queue = Circular_Queue< Packet >;

    protected:

        Packet_Queue input_queue;

    public:

        Consumer(size_t input_queue_size = default_input_queue_size) : input_queue(input_queue_size)
        {
        }

        virtual ~Consumer()
        {
            input_queue.cancel ();
        }

    public:

        void handle (const std::byte * data, size_t size)
        {
            input_queue.emplace (data, size);
        }

    };

    template< class CLASS >
    inline Consumer * consumer_cast (CLASS * instance)
    {
        return dynamic_cast< Consumer * >(instance);
    }

}
