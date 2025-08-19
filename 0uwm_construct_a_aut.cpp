#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

// Automated Script Monitor class
class AutoMonitor {
private:
    string scriptDir; // directory to monitor for script files
    vector<string> scriptFiles; // list of script files to monitor
    bool running; // flag to indicate if the monitor is running

public:
    AutoMonitor(string dir) : scriptDir(dir), running(false) {}

    // start monitoring script directory
    void startMonitoring() {
        running = true;
        thread monitoringThread([this]() {
            while (running) {
                // check for new script files in the directory
                updateScriptFiles();

                // execute each script file
                for (const string& script : scriptFiles) {
                    cout << "Executing script: " << script << endl;
                    // todo: implement script execution logic
                    this_thread::sleep_for(chrono::seconds(1)); // simulate script execution
                }

                // wait for 10 seconds before checking again
                this_thread::sleep_for(chrono::seconds(10));
            }
        });
        monitoringThread.detach();
    }

    // stop monitoring script directory
    void stopMonitoring() {
        running = false;
    }

private:
    // update the list of script files in the directory
    void updateScriptFiles() {
        vector<string> newScriptFiles;
        string file;
        ifstream dirList(scriptDir);
        while (getline(dirList, file)) {
            newScriptFiles.push_back(file);
        }
        dirList.close();
        scriptFiles = newScriptFiles;
    }
};

int main() {
    // create an instance of the AutoMonitor class
    AutoMonitor monitor("scripts/");

    // start monitoring the script directory
    monitor.startMonitoring();

    // wait for 30 seconds before stopping the monitor
    this_thread::sleep_for(chrono::seconds(30));
    monitor.stopMonitoring();

    return 0;
}