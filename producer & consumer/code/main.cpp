
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <iostream>
#include <latch>
#include <thread>

#include "Consumer.hpp"
#include "declarations.hpp"
#include "Module.hpp"
#include "Module_Factory.hpp"
#include "Producer.hpp"

using namespace udit;

int main ()
{
    // Se crean instancias de los módulos:

    auto  registry_module = Module_Factory::create<  Registry_Module > ();
    auto    filter_module = Module_Factory::create<    Filter_Module > ();
    auto generator_module = Module_Factory::create< Generator_Module > ();

    // Se establece qué módulo será el consumidor de cada productor:

    producer_cast (generator_module.get ())->set_target (consumer_cast (  filter_module.get ()));
    producer_cast (   filter_module.get ())->set_target (consumer_cast (registry_module.get ()));

    // Se inician los módulos (cada uno en su hilo):

    std::latch latch(3);

     registry_module->start (&latch);
       filter_module->start (&latch);
    generator_module->start (&latch);

    // Se espera a que todos los módulos se hayan iniciado y estén listos:

    latch.wait ();

    // Se duerme el hilo principal para dejar que los módulos trabajen durante un tiempo:

    std::this_thread::sleep_for (std::chrono::seconds(5));

    // Al salir de la función se destruirán los módulos deteniéndolos.

    return 0;
}
