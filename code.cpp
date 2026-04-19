#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

using namespace std;
namespace fs = std::filesystem;

//DYNAMIC MEMORY MANAGEMENT
class FileBuffer {
private:
    char* data;
    size_t size;
public:
    FileBuffer() : data(nullptr), size(0) {}
    bool load(fs::path p) {
        size = fs::file_size(p);
        data = new char[size];
        ifstream in(p, ios::binary);
        return (bool)in.read(data, size);
    }
    void xorProcess(char key) {
        for (size_t i = 0; i < size; i++) data[i] ^= key;
    }
    bool save(fs::path p) {
        ofstream out(p, ios::binary);
        bool res = (bool)out.write(data, size);
        delete[] data; data = nullptr; // Manual cleanup
        return res;
    }
    ~FileBuffer() { if (data) delete[] data; }
};

// GLOBAL DEFENSE SETTINGS
bool DefenseSystemActive = true;
const int SECRET_KEY = 1234;
const char CRYPTO_KEY = 0xAC;

//DETECTION & PREVENTION LOGIC
void triggerDefense(fs::path path) {
    cout << "\n[!!!] DETECTION ALERT: Rapid file encryption detected!\n";
    cout << "[Defense] Behavioral analysis confirms Ransomware activity.\n";
    cout << "[Defense] Killing malicious process and restoring from backup...\n";
    
    fs::path bkp = path / ".secret_backup";
    for (const auto& entry : fs::directory_iterator(bkp)) {
        fs::copy_file(entry.path(), path / entry.path().filename(), fs::copy_options::overwrite_existing);
    }
    cout << "✅ System Protected. Attack mitigated successfully.\n";
}

void runSimulation(fs::path path) {
    int encryptedCounter = 0;

    for (const auto& entry : fs::directory_iterator(path)) {
        
        if (entry.is_regular_file() && 
            entry.path().extension() != ".LOCKED" && 
            entry.path().extension() != ".exe" &&  
            entry.path().filename() != "RECOVER.txt") {
            
            if (DefenseSystemActive && encryptedCounter >= 2) {
                triggerDefense(path);
                return;
            }

            FileBuffer fb;
            if (fb.load(entry.path())) {
                this_thread::sleep_for(chrono::milliseconds(600));
                fb.xorProcess(CRYPTO_KEY);
                
                if (fb.save(entry.path().string() + ".LOCKED")) {
                    fs::remove(entry.path());
                    encryptedCounter++;
                    cout << "[Attack] Locked: " << entry.path().filename() << endl;
                }
            }
        }
    }
}

int main() {
    // Demo setup: Creating files
    for(int i=1; i<=4; i++) {
        ofstream f("file" + to_string(i) + ".txt");
        f << "Critical user data in file " << i; f.close();
    }

    cout << "---Proactive Defense Simulation---\n";
    cout << "Enter target folder (type '.'): ";
    string pInput; getline(cin, pInput);
    fs::path targetPath(pInput);

    cout << "Enable Proactive Detection & Prevention? (y/n): ";
    char def; cin >> def;
    DefenseSystemActive = (def == 'y' || def == 'Y');

    // LAYER 1: PREVENTION (Automatic Backup)
    cout << "\n[Prevention] Creating secure file snapshots...\n";
    fs::path bkpDir = targetPath / ".secret_backup";
    fs::create_directories(bkpDir);
    for (const auto& e : fs::directory_iterator(targetPath)) {
        if (e.is_regular_file()) fs::copy(e.path(), bkpDir / e.path().filename(), fs::copy_options::overwrite_existing);
    }

    // LAYER 2: DETECTION (Attack Simulation)
    cout << "[System] Monitoring directory for suspicious activity...\n";
    runSimulation(targetPath);

    // Final Options
    cout << "\n1. Manual Decrypt\n2. Exit\nChoice: ";
    int choice; cin >> choice;
    if (choice == 1) {
        int k; cout << "Key: "; cin >> k;
        if (k == SECRET_KEY) {
            for (const auto& e : fs::directory_iterator(targetPath)) {
                if (e.path().extension() == ".LOCKED") {
                    FileBuffer fb; fb.load(e.path()); fb.xorProcess(CRYPTO_KEY);
                    string s = e.path().string();
                    fb.save(s.substr(0, s.length() - 7));
                    fs::remove(e.path());
                }
            }
            cout << "✅ Decryption complete.\n";
        }
    }
    return 0;
}