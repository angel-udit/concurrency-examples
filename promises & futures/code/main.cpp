
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <iostream>
#include <thread>

#include "Task_Queue.hpp"

using namespace std;
using namespace udit;

namespace
{

    void task_execution_function (Task_Queue & task_queue)
    {
        while (not task_queue.empty ())
        {
            task_queue.front ().invoke ();
            task_queue.pop   ();
        }
    }

    void job1 ()
    {
        cout << "Processing job1" << endl;
    }

    float job2 (const float & a, const float & b)
    {
        cout << "Processing job2: " << a << " + " << b << endl;
        return a + b;
    }

}

int main ()
{
    // Primero se agregan tareas a una cola:

    Task_Queue task_queue;

    auto job1_future = task_queue.push (job1);
    auto job2_future = task_queue.push (job2, 1234.f, 4321.f);

    // Luego se inicia un hilo que ejecutará todas las tareas de la cola:

    std::jthread task_execution_thread(task_execution_function, std::ref(task_queue));

    // Por último, se espera a que las tareas se hayan ejecutado para procesar su resultado:

    job1_future.wait ();

    float job2_result = job2_future.get ();

    cout << "The result of job2 is " << job2_result << endl;

    return 0;
}
