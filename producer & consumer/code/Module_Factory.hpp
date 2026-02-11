
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <memory>

namespace udit
{

    class Module;

    /** Esta clase  proporciona un método estático para crear instancias de cualquier clase que
      * herede de la clase Module.
      * Para que funcione se debe crear una especialización del método create() para cada clase.
      * Esto permite crear instancias de clases con sólo disponer de una declaración adelantada.
      */
    class Module_Factory
    {
    public:

        template< class MODULE_CLASS >
        static std::unique_ptr< Module > create ();

    };

}
