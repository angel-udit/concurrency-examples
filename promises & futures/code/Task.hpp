
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <future>

namespace udit
{

    /** Esta clase es necesaria para poder crear punteros que apunten a cualquier especialización
      * de la plantilla de la clase Task (cada especialización es una clase distinta).
      */
    class Task_Base
    {
    public:

        virtual ~Task_Base() = default;

        virtual void invoke () = 0;
    };

    template< typename RESULT_TYPE >
    class Task : public Task_Base
    {
    private:

        /** std::packaged_task combina un puntero a una función con una promesa de la cual se puede
          * obtener un futuro que permitirá esperar a que la tarea se ejecute y obtener su resultado.
          */
        std::packaged_task< RESULT_TYPE() > packaged_task;

    public:

        Task(const std::function<RESULT_TYPE()> & function) : packaged_task(function)
        {
        }

        Task(std::function<RESULT_TYPE()> && function) : packaged_task(function)
        {
        }

        Task(Task && other) : packaged_task(std::move(other.packaged_task))
        {
        }

        Task(const Task & ) = delete;
        Task & operator = (const Task & ) = delete;

    public:

        std::future<RESULT_TYPE> get_future ()
        {
            return packaged_task.get_future ();
        }

        void invoke () override
        {
            packaged_task ();
        }
    };

}
