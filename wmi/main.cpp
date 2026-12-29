/**
 * Entry point for the WMI hardware client.
 * Collects this PC's hardware info through WmiManager, then prints it as JSON
 * (to paste into the UI at signup) and as a readable summary.
 */

#include "WmiManager.h"
#include "hardware_json.h"
#include <iostream>
#include <string>
#include <array>
using std::cout, std::endl;


constexpr std::size_t num_data_types = 11; // Number of items in the retrievals array
constexpr DWORD live_interval_ms = 1000; // Sleep time for live_interval in ms

int main(int argc, char* argv[]) {
    WmiManager wm;
    HRESULT hr = wm.initialize();
    if (FAILED(hr)) {
        std::cerr << "Failed to initialize WMI. Error 0x" << std::hex << hr
        << std::dec << ": " << std::system_category().message(hr) << std::endl;
        return 1;
    }
    const bool live = argc > 1 && std::string(argv[1]) == "--live"; 
    // Static hardware properties to query from WMI.
    const std::array<WmiManager::DataType, num_data_types> retrievals = {
        WmiManager::DataType::CPU_CORES, WmiManager::DataType::CPU_NAME,
        WmiManager::DataType::CPU_MAX_CLOCK_SPEED, WmiManager::DataType::CPU_DESCRIPTION,
        WmiManager::DataType::CPU_ARCHITECTURE, WmiManager::DataType::GPU_NAME,
        WmiManager::DataType::GPU_DESCRIPTION, WmiManager::DataType::RAM_MAX_SPEED,
        WmiManager::DataType::RAM_DESCRIPTION, WmiManager::DataType::DEVICE_NAME,
        WmiManager::DataType::OS_CAPTION
    };
    
    while (live) {
        ULONGLONG initial_time = GetTickCount64();
        // update usage, check hr, print the usage JSON, sleep 2 seconds
        hr = wm.update_live_usage_metrics();
        if (FAILED(hr)) {
            std::cerr << "Error 0x" << std::hex << hr << std::dec << ": "
             << std::system_category().message(hr) << std::endl;
        }
        cout << usage_to_json(wm) << endl;

        // Calculate the time to sleep to keep it consistent
        ULONGLONG final_time = GetTickCount64();
        ULONGLONG total_time = final_time - initial_time;
        if (total_time < live_interval_ms) {
            Sleep(live_interval_ms - total_time);
        }
    }

    // Query each property; WmiManager stores the results for the getters used below.
    for (const WmiManager::DataType type : retrievals) {
        HRESULT hr = wm.retrieve_static_data(type);
        if (FAILED(hr)) {
            std::cerr << "Error 0x" << std::hex << hr << std::dec << ": "
             << std::system_category().message(hr) << std::endl;
        }
    }
    wm.update_live_usage_metrics(); // Updates frontend

    // JSON format of the device info; not yet implemented automatic transfer into database,
    // so the user must copy and paste this info into the ui when creating an account.
    cout << "JSON FORMAT OF DEVICE INFO: COPY AND PASTE" << endl << endl;
    cout << static_snapshot_to_json(wm) << endl << endl;

    cout << "---------- RESULTS ----------" << endl;
    cout << "This CPU has " << wm.get_physical_cpu_cores() << " physical cores." << endl;
    cout << "This CPU has the name: " << wm.get_cpu_name() << endl;
    cout << "This CPU has a max clock speed of: " << wm.get_cpu_max_clock_speed() << " MHz" << endl;
    cout << "This CPU has the description: " << wm.get_cpu_description() << endl;
    cout << "This CPU has the architecture: " << wm.get_architecture() << endl;
    cout << "This GPU has the name: " << wm.get_gpu_name() << endl;
    cout << "This GPU has the description: " << wm.get_gpu_description() << endl;
    cout << "This RAM has the max speed of: " << wm.get_ram_max_speed() << " MT/s" << endl;
    cout << "This RAM has the description: " << wm.get_ram_description() << endl;
    cout << "This device has the name: " << wm.get_device_name() << endl;
    cout << "This OS: " << wm.get_os_caption() << endl;
    cout << endl;
    cout << "Approximate CPU usage: " << wm.get_cpu_usage_percent() << " %" << endl;
    cout << "Approximate RAM usage: " << wm.get_ram_usage_percent() << " %" << endl;
    cout << "-----------------------------" << endl;

    return 0;
}
