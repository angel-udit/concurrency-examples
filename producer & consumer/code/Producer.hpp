
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <cassert>

#include "declarations.hpp"
#include "Packet_Stream.hpp"

namespace udit
{

    /** Las clases que heredan de esta clase actúan como productoras de datos.
      */
    class Producer : public Packet_Stream
    {
    protected:

        Consumer * target = nullptr;

    public:

        virtual ~Producer() = default;

    public:

        void set_target (Consumer * new_target)
        {
            target = new_target;
        }

        bool has_a_target ()
        {
            return target != nullptr;
        }
    };

    template< class CLASS >
    inline Producer * producer_cast (CLASS * instance)
    {
        return  dynamic_cast< Producer * >(instance);
    }

}
