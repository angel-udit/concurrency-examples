
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <algorithm>
#include <cassert>
#include <iostream>

#include "Filter_Module.hpp"
#include "Module_Factory.hpp"

namespace udit
{

    /** Especialización de Module_Factory::create() que crea instancias de Filter_Module.
      */
    template<>
    std::unique_ptr< Module > Module_Factory::create< Filter_Module > ()
    {
        return std::make_unique< Filter_Module > ();
    }

    void Filter_Module::run (std::stop_token stop_token)
    {
        assert(has_a_target ());

        size_t packet_counter = 0;

        while (not stop_token.stop_requested ())
        {
            auto packet = input_queue.pop ();

            if (packet)
            {
                process (packet.value ());

                ++packet_counter;
            }
        }

        std::cout << "The Filter_Module processed " << packet_counter << " packets." << std::endl;
    }

    void Filter_Module::process (const Packet & packet)
    {
        static thread_local size_t matches = 0;

        if (search_mark (packet.data (), packet.size ()) == true)
        {
            target->handle (packet.data (), packet.size ());
        }
    }

    bool Filter_Module::search_mark (const std::byte * data, size_t size)
    {
        auto data_end = data + size;
        auto mark_end = mark + sizeof(mark);

        return std::search (data, data_end, mark, mark_end) != data_end;
    }

}
