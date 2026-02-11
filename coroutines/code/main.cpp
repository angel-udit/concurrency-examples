
// Este código es de dominio público
// angel.rodriguez@udit.es

#include <iostream>
#include <string>
#include <thread>

#include "Awaitable_Example.hpp"
#include "Deferred.hpp"
#include "Generator.hpp"
#include "Resumable.hpp"

using namespace std;
using namespace udit;

namespace
{

    /** Esta corrutina hace un trabajo (que podría ser potencialmente largo/costoso) y se suspende
      * a sí misma periódicamente para permitir ejecutar otro código en el mismo hilo.
      * No genera ningún valor intermedio ni produce un resultado final.
      */
    Resumable resumable_coroutine ()
    {
        cout << "\nResumable coroutine (counting from 1 to 10):\n";

        for (int i = 1; i <= 10; ++i)
        {
            cout << i;

            co_await std::suspend_always();         // Suspende la corrutina para permitir que se
        }                                           // ejecute otro código

        cout << endl;
    }

    /** Muestra cómo se usa una corrutina que se autosuspende mientras hace una tarea sin generar ni
      * retornar algún valor.
      */
    void use_resumable_coroutine ()
    {
        auto resumable = resumable_coroutine ();

        while (not resumable.done ())
        {
            cout << ", ";

            resumable.resume ();
        }
    }

    // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

    /** Esta corrutina hace un trabajo (que podría ser potencialmente largo/costoso) con el objetivo
      * de producir un resultado final y se suspende a sí misma periódicamente para permitir ejecutar
      * otro código en el mismo hilo mientras tanto.
      */
    Deferred<int> deferred_coroutine (unsigned seed, unsigned count)
    {
        cout << "\nDeferred coroutine (adding " << count << " pseudorandom values with seed = " << seed << "):\n";

        srand (seed);

        int total = 0;

        for (unsigned i = 0; i < count; ++i)
        {
            total += rand ();

            co_await std::suspend_always();         // Suspende la corrutina para permitir que se
        }                                           // ejecute otro código

        co_return total;
    }

    /** Muestra cómo se usa una corrutina que se autosuspende mientras calcula un valor que retornará
      * más adelante.
      */
    void use_deferred_coroutine ()
    {
        auto deferred = deferred_coroutine (123456, 10);

        while (not deferred.done ())
        {
            cout << '.';

            deferred.resume ();
        }

        std::cout << "\nFinal value = " << deferred.result ().value () << std::endl;
    }

    // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

    /** Esta corrutina genera valores para ser recogidos donde se inició la corrutina. Por cada valor
      * que genera se suspende automáticamente para permitir que se ejecute el código que controla la
      * corrutina de modo que este pueda recoger el valor y hacer algo con él.
      */
    Generator<int> generator_coroutine ()
    {
        cout << "\nGenerator coroutine (generating values from 1 to 10):\n";

        for (int i = 1; i <= 10; ++i)
        {
            co_yield i;
        }
    }

    /** Muestra cómo se usa una corrutina que se autosuspende mientras genera valores, primero de modo
      * manual y luego dentro de un bucle for-each.
      */
    void use_generator_coroutine ()
    {
        // Uso manual:

        auto generator = generator_coroutine ();

        while (not generator.done ())
        {
            cout << generator.current ().value () << ", ";

            generator.resume ();
        }

        cout << endl;

        // Uso automatizado dentro de un bucle for:

        for (int value : generator_coroutine ())
        {
            cout << value << ", ";
        }

        cout << endl;
    }

    // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

    /** Esta corrutina muestra la combinación de co_await con un "awaitable". Lo habitual es que ello
      * suspenda la corrutina hasta que el awaitable produzca un resultado que luego se puede recoger
      * en la propia corrutina.
      */
    Deferred<string> awaiter_coroutine ()
    {
        cout << "\nAwaiter coroutine (returning a value after an elapsed time):\n";

        string result = co_await Awaitable_Example{};

        co_return result;
    }

    /** Muestra cómo se usa una corrutina que espera a que un awaitable realice un trabajo y produzca
      * un resultado.
      */
    void use_awaiter_coroutine ()
    {
        auto awaiter = awaiter_coroutine ();

        while (not awaiter.done ())
        {
            this_thread::sleep_for (100ms);

            cout << '.';
        }

        std::cout << '\n' << awaiter.result ().value () << std::endl;
    }

}

int main ()
{
    use_resumable_coroutine ();
    use_deferred_coroutine  ();
    use_generator_coroutine ();
    use_awaiter_coroutine   ();

    return 0;
}
