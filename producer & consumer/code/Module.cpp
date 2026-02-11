
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <cassert>
#include "Module.hpp"

namespace udit
{

    void Module::start (std::latch * latch)
    {
        assert(thread == nullptr);

        thread = std::make_unique< std::jthread >
        (
            [this, latch] (std::stop_token stop_token)
            {
                starter (stop_token, latch);
            }
        );
    }

    void Module::stop ()
    {
        if (thread)
        {
            thread->request_stop ();

            thread.reset ();                // Joins and deletes the thread
        }
    }

    void Module::starter (std::stop_token stop_token, std::latch * latch)
    {
        if (latch) latch->arrive_and_wait ();

        run (stop_token);
    }

}
