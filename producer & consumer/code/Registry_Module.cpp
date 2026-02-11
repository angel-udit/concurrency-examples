
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <cassert>
#include <chrono>
#include <iostream>
#include <iomanip>

#include "Module_Factory.hpp"
#include "Registry_Module.hpp"

namespace udit
{

    /** Especialización de Module_Factory::create() que crea instancias de Registry_Module.
      */
    template<>
    std::unique_ptr< Module > Module_Factory::create< Registry_Module > ()
    {
        return std::make_unique< Registry_Module > ();
    }

    void Registry_Module::run (std::stop_token stop_token)
    {
        while (not stop_token.stop_requested ())
        {
            auto packet = input_queue.pop ();

            if (packet)
            {
                process (packet.value ());
            }
        }

        std::cout << "The Registry_Module recorded " << registry.size () << " packets." << std::endl;
    }

    void Registry_Module::process (const Packet & packet)
    {
        registry.insert ({ packet, std::chrono::system_clock::now () });

        dump_registry ();
    }

    void Registry_Module::dump_registry ()
    {
        std::cout << "Registry_Module contents updated:\n    Number of records: " << registry.size () << '\n';

        size_t index = 0;

        for (auto & record : registry)
        {
            const time_t time = std::chrono::system_clock::to_time_t (record.timestamp);

            std::cout << "\t#" << index++ << ":\t" << std::put_time (std::localtime (&time), "%c") << "  size=" << record.packet.size () << '\n';
        }

        std::cout << std::endl;
    }

}
