
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <latch>
#include <thread>

namespace udit
{

    /** Esta clase encapsula la funcionalidad de ejecutar un método run() en un hilo propio que se
      * puede iniciar y detener bajo demanda.
      */
    class Module
    {
    private:

        std::unique_ptr< std::jthread > thread;

    public:

        virtual ~Module()
        {
            stop ();
        }

    public:

        bool is_running () const
        {
            return thread != nullptr;
        }

    public:

        void start (std::latch * latch = nullptr);
        void stop ();

    protected:

        virtual void run (std::stop_token stop_token) = 0;

    private:

        void starter (std::stop_token stop_token, std::latch * latch);

    };

}
