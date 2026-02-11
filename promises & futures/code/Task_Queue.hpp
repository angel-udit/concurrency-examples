
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#pragma once

#include <future>
#include <memory>
#include <queue>

#include "Task.hpp"

namespace udit
{

    class Task_Queue
    {

        std::queue< std::unique_ptr< Task_Base > > queue;

    public:

        Task_Queue() = default;
        Task_Queue(const Task_Queue & ) = delete;
        Task_Queue & operator = (const Task_Queue & ) = delete;

    public:

        bool empty () const
        {
            return queue.empty ();
        }

        Task_Base & front ()
        {
            return *queue.front ();
        }

        template< typename RESULT_TYPE, typename ...ARGUMENTS >
        std::future<RESULT_TYPE> push (RESULT_TYPE (*function) (const ARGUMENTS & ...), const ARGUMENTS & ...arguments)
        {
            auto task   = std::make_unique< Task<RESULT_TYPE> > (std::bind (function, arguments...));
            auto future = task->get_future ();

            queue.emplace (std::move (task));

            return future;
        }

        void pop ()
        {
            queue.pop ();
        }

    };

}
