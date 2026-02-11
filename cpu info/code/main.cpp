
// Este código es de dominio público
// angel.rodriguez@udit.es
// 2025

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <libcpuid.h>
#include <sstream>

#if defined __APPLE__
    #include <sys/sysctl.h>
#endif

using std::cout;
using std::endl;

namespace
{

    const char * cpu_purpose_string[] =
    {
        "general purpose",
	    "performance",
        "efficiency",
	    "low-power efficiency",
	    "ultimate performance",
    };

    template< typename VALUE_TYPE >
    bool get_sysctl_value (const char * key, VALUE_TYPE & value)
    {
        size_t value_size = sizeof(value);
        
        return sysctlbyname (key, &value, &value_size, NULL, 0) == 0;
    }

    template< typename VALUE_TYPE >
    void print_feature (const char * message, const char * feature_key, const char * suffix = nullptr)
    {
        VALUE_TYPE value;
        
        if (get_sysctl_value(feature_key, value))
        {
            cout << message << value << (suffix ? suffix : "") << '\n';
        }
    }

    template< typename VALUE_TYPE >
    void print_feature (const char * message, const std::string & feature_key, const char * suffix = nullptr)
    {
         print_feature<VALUE_TYPE> (message, feature_key.c_str (), suffix);
    }

    void analyze_apple_cpu ()
    {
    #if defined __APPLE__
        
        cout << "\nAnalyzing Apple device CPU:" << "\n\n";
        
        print_feature<char[1024]> ("CPU model: ............ ", "machdep.cpu.brand_string");
        print_feature< uint32_t > ("Physical cores: ....... ", "machdep.cpu.core_count"  );
        print_feature< uint32_t > ("Logical CPUs: ......... ", "machdep.cpu.thread_count");
        
        uint32_t performance_levels = 0;
        size_t   performance_levels_size = sizeof(performance_levels);
        
        if (sysctlbyname ("hw.nperflevels", &performance_levels, &performance_levels_size, NULL, 0) == 0)
        {
            cout << "Performance levels: ... " << performance_levels << '\n';
            
            for (uint32_t performance_level = 0; performance_level < performance_levels; ++performance_level)
            {
                cout << "\nPerformance level " << performance_level << ":\n";
                
                std::ostringstream key_preffix_buffer;
                
                key_preffix_buffer << "hw.perflevel" << performance_level << '.';
                
                std::string key_preffix = key_preffix_buffer.str ();
                
                print_feature<char[1024]> ("Level category: ....... ", key_preffix + "name"          );
                print_feature< uint32_t > ("Physical cores: ....... ", key_preffix + "physicalcpu"   );
                print_feature< uint32_t > ("Logical CPUs: ......... ", key_preffix + "logicalcpu"    );
                print_feature< uint32_t > ("Total logical CPUs: ... ", key_preffix + "logicalcpu_max");
                print_feature< uint32_t > ("L1 ins. cache size: ... ", key_preffix + "l1icachesize", " bytes (x N)");
                print_feature< uint32_t > ("L1 data cache size: ... ", key_preffix + "l1dcachesize", " bytes (x N)");
                print_feature< uint32_t > ("L2 cache size: ........ ", key_preffix + "l2cachesize" , " bytes"      );
            }
        }
        
        cout << endl;
            
    #endif
    }

}

int main ()
{
    // Se analizan las características de la CPU:

    if (not cpuid_present ())
    {
        cout << "This CPU is not supported by libcpuid." << endl;
        
        #if defined __APPLE__
            analyze_apple_cpu ();
            return 0;
        #else
            return -1;
        #endif
    }
    
    cpu_id_t       cpu;
    cpu_raw_data_t cpu_raw_data;

    if (cpuid_get_raw_data (&cpu_raw_data) < 0 || cpu_identify (&cpu_raw_data, &cpu) < 0)
    {
        cout << "CPU analysis failed." << endl;
        return -1;
    }

    // Se muestra la información básica de la CPU:

    cout
        << "CPU model: ............ " << cpu.brand_str            << '\n'
        << "Fabrication node: ..... " << cpu.technology_node      << '\n'
        << "Base frequency: ....... " << cpu_clock ()             << " MHz\n"
        << "Physical cores: ....... " << cpu.num_cores            << '\n'
        << "Logical CPUs: ......... " << cpu.num_logical_cpus     << '\n'
        << "Total logical CPUs: ... " << cpu.total_logical_cpus   << '\n'
        << "L1 ins. cache size: ... " << cpu.l1_instruction_cache << " KB (x N1)\n"
        << "L1 data cache size: ... " << cpu.l1_data_cache        << " KB (x N1)\n"
        << "L2 cache size: ........ " << cpu.l2_cache             << " KB (x N2)\n"
        << "L3 cache size: ........ " << cpu.l3_cache             << " KB\n"
        <<  endl;

    // Se muestra la categoría de cada uno de las CPUs lógicas (alto rendimiento, bajo consumo, etc.):
    
    for (int logical_cpu_index = 0; logical_cpu_index < cpu.total_logical_cpus; ++logical_cpu_index)
    {
        cout << "Logical CPU " << std::setw (2) << std::setfill (' ') << logical_cpu_index;

        if
        (
            cpuid_get_raw_data_core (&cpu_raw_data, logical_cpu_index) < 0 &&
            cpu_identify (&cpu_raw_data, &cpu) < 0
        )
        {
            cout << " could not be categorized\n";
        }
        else
        {
            cout << " type: " << cpu_purpose_string[cpu.purpose]  << '\n';
        }
    }

    cout << endl;

    return 0;
}
