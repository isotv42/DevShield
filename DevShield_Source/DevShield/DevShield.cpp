#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <map>
#include <Windows.h>

namespace fs = std::filesystem;

// Konsol Rengi Yardimcisi
void setConsoleColor(WORD color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

// Tehdit Imzasi Yapisi
struct HeuristicPattern {
    std::string pattern;
    std::string description;
    int weight; // Risk Puani
};

// Gelismis Tehdit Veritabani
const std::vector<HeuristicPattern> HEURISTIC_DATABASE = {
    // Yuksek Riskli Zararli Yapilar
    {"NtUnmapViewOfSection", "Process Hollowing (Advanced Memory Unmapping)", 40},
    {"CreateRemoteThread", "Process Injection (Remote Thread Creation)", 35},
    {"QueueUserAPC", "APC Queue Injection Technique", 35},
    {"WriteProcessMemory", "Direct Remote Process Memory Write", 30},
    {"powershell -enc", "Base64 Encoded PowerShell Command", 35},
    {"powershell -encodedcommand", "Base64 Encoded PowerShell Command", 35},
    {"vssadmin delete shadows", "Shadow Copy Deletion (Ransomware Behavior)", 50},
    {"ExecutionPolicy Bypass", "PowerShell Execution Policy Bypass", 25},
    {"certutil -urlcache", "Certutil Hidden File Download", 30},
    {"bitsadmin /transfer", "Bitsadmin Background Transfer", 25},
    {"CurrentVersion\\Run", "Windows Startup Registry Persistence", 30},

    // Dynamic API & Evasion Teknikleri
    {"GetProcAddress", "Dynamic API Resolution (Evasion Risk)", 15},
    {"VirtualAllocEx", "Remote Process Memory Allocation", 20},
    {"VirtualProtect", "Memory Protection Modification (Hooking/Bypass)", 15},
    {"discord.com/api/webhooks", "Discord Webhook Data Exfiltration", 20},
    {"api.telegram.org/bot", "Telegram Bot API Connection", 20},
    {"URLDownloadToFile", "Download File To Local Disk", 15},
    {"IsDebuggerPresent", "Anti-Debug / Analysis Evasion", 10}
};

// Shannon Entropy Hesaplayici (0.0 - 8.0)
double calculateEntropy(const std::string& data) {
    if (data.empty()) return 0.0;

    std::map<unsigned char, int> frequencies;
    for (unsigned char c : data) {
        frequencies[c]++;
    }

    double entropy = 0.0;
    double dataSize = static_cast<double>(data.size());

    for (const auto& pair : frequencies) {
        double p = pair.second / dataSize;
        entropy -= p * (std::log2(p));
    }

    return entropy;
}

// Yorum Satirlarini Ayiklama (False Positive Önleyici)
std::string removeComments(const std::string& code) {
    std::string result;
    bool inSingleComment = false;
    bool inMultiComment = false;

    for (size_t i = 0; i < code.length(); ++i) {
        if (inSingleComment && code[i] == '\n') {
            inSingleComment = false;
            result += '\n';
        }
        else if (inMultiComment && code[i] == '*' && i + 1 < code.length() && code[i + 1] == '/') {
            inMultiComment = false;
            i++;
        }
        else if (!inSingleComment && !inMultiComment) {
            if (code[i] == '/' && i + 1 < code.length() && code[i + 1] == '/') {
                inSingleComment = true;
                i++;
            }
            else if (code[i] == '/' && i + 1 < code.length() && code[i + 1] == '*') {
                inMultiComment = true;
                i++;
            }
            else {
                result += code[i];
            }
        }
    }
    return result;
}

// Shellcode / Dense Hex Array Tespiti (Akilli Filtre)
bool containsDenseHexArray(const std::string& line) {
    int hexCount = 0;
    for (size_t i = 0; i < line.length(); ++i) {
        if (line[i] == '0' && i + 1 < line.length() && (line[i + 1] == 'x' || line[i + 1] == 'X')) {
            hexCount++;
            if (hexCount > 12) return true; // 12'den fazla hex yan yana ise yakalar
        }
    }
    return false;
}

// Akilli XOR Emulasyon Engine
bool scanXORObfuscation(const std::string& line, std::string& matchedPattern) {
    if (line.find("0x") == std::string::npos && line.find("\\x") == std::string::npos) {
        return false;
    }

    const std::vector<unsigned char> commonKeys = { 0x5A, 0x55, 0xFF, 0x01, 0xAA };

    for (unsigned char key : commonKeys) {
        std::string decrypted = line;
        for (size_t i = 0; i < decrypted.size(); ++i) {
            decrypted[i] = decrypted[i] ^ key;
        }

        for (const auto& item : HEURISTIC_DATABASE) {
            if (decrypted.find(item.pattern) != std::string::npos) {
                std::stringstream ss;
                ss << item.pattern << " [Unmasked with Key: 0x" << std::hex << (int)key << "]";
                matchedPattern = ss.str();
                return true;
            }
        }
    }
    return false;
}

// Düzeltilmiş ASCII Banner
void printHeader() {
    setConsoleColor(11); // Bright Cyan
    std::cout << R"(
 ____              ____  _     _  
 |  _ \  _____   __/ ___|| |__ (_) ___| |  __| |
 | | | |/ _ \ \ / /\___ \| '_ \| |/ _ \ | / _` |
 | |_| |  __/\ V /  ___) | | | | |  __/ || (_| |
 |____/ \___| \_/  |____/|_| |_|_|\___|_| \__,_|
)";

    setConsoleColor(14); // Yellow
    std::cout << " ========================================================\n";
    std::cout << "   DevShield CLI v4.0 - Advanced Heuristic & Entropy Engine\n";
    std::cout << "   Source Code Threat, Injection & Evasion Detector\n";
    setConsoleColor(8); // Dark Gray
    std::cout << " ========================================================\n\n";
    setConsoleColor(7);
}

int main() {
    SetConsoleOutputCP(65001);
    system("title DevShield v4.0 - Heuristic Source Scanner");

    printHeader();

    std::string targetDirectory;

    while (true) {
        setConsoleColor(15);
        std::cout << "  [?] Target project directory (Press Enter for current): ";
        setConsoleColor(7);
        std::getline(std::cin, targetDirectory);

        if (targetDirectory.empty()) {
            targetDirectory = fs::current_path().string();
        }

        if (targetDirectory.size() >= 2 && targetDirectory.front() == '"' && targetDirectory.back() == '"') {
            targetDirectory = targetDirectory.substr(1, targetDirectory.size() - 2);
        }

        if (fs::exists(targetDirectory) && fs::is_directory(targetDirectory)) {
            break;
        }
        else {
            setConsoleColor(12);
            std::cout << "  [-] Error: Invalid directory path! Please try again.\n\n";
            setConsoleColor(7);
        }
    }

    setConsoleColor(10);
    std::cout << "\n  [+] Target Path Verified: " << targetDirectory << "\n";

    setConsoleColor(14);
    std::cout << "  [?] Start Heuristic & Entropy Scan? (y/n): ";
    setConsoleColor(7);

    char choice;
    std::cin >> choice;
    std::cin.ignore();

    if (choice != 'y' && choice != 'Y') {
        setConsoleColor(12);
        std::cout << "\n  [-] Scan cancelled by user.\n";
        setConsoleColor(7);
        return 0;
    }

    std::cout << "\n";
    setConsoleColor(11);
    std::cout << "  [*] Analyzing source code & calculating threat matrices...\n";
    setConsoleColor(8);
    std::cout << "  --------------------------------------------------------\n\n";
    setConsoleColor(7);

    int scannedFiles = 0;
    int totalProjectScore = 0;
    int detectedDangersCount = 0;

    try {
        for (const auto& entry : fs::recursive_directory_iterator(targetDirectory)) {
            if (entry.is_regular_file()) {
                scannedFiles++;
                std::string ext = entry.path().extension().string();
                std::string filePath = entry.path().string();
                std::string fileName = entry.path().filename().string();

                // 1. Visual Studio / C# Proje Yapılandırma Taraması
                if (ext == ".vcxproj" || ext == ".csproj") {
                    std::ifstream file(filePath);
                    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

                    if (content.find("<PreBuildEvent>") != std::string::npos ||
                        content.find("<PostBuildEvent>") != std::string::npos ||
                        content.find("<Exec Command=") != std::string::npos) {

                        setConsoleColor(12);
                        std::cout << "  [!] [CRITICAL] Hidden PreBuild / Exec Command Detected!\n";
                        setConsoleColor(7);
                        std::cout << "      File: " << fileName << "\n";
                        std::cout << "      Path: " << filePath << "\n\n";
                        totalProjectScore += 45;
                        detectedDangersCount++;
                    }
                }

                // 2. Kaynak Kod & Script Taraması
                if (ext == ".cpp" || ext == ".h" || ext == ".hpp" || ext == ".c" ||
                    ext == ".cs" || ext == ".py" || ext == ".bat" || ext == ".ps1") {

                    std::ifstream file(filePath);
                    std::string rawContent((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

                    if (rawContent.empty()) continue;

                    // DOSYA BAZLI ENTROPY ANALİZİ
                    double fileEntropy = calculateEntropy(rawContent);
                    if (rawContent.size() > 200 && fileEntropy > 7.1) {
                        setConsoleColor(12);
                        std::cout << "  [!] [HIGH ENTROPY] Encrypted / Packed File Detected! (Entropy: "
                            << std::fixed << std::setprecision(2) << fileEntropy << ")\n";
                        setConsoleColor(7);
                        std::cout << "      File: " << fileName << "\n\n";
                        totalProjectScore += 30;
                        detectedDangersCount++;
                    }

                    // Yorum satirlarini temizle (False Positive engellemek icin)
                    std::string cleanCode = removeComments(rawContent);
                    std::stringstream ss(cleanCode);
                    std::string line;
                    int lineNumber = 1;

                    while (std::getline(ss, line)) {
                        // Dense Hex Array / Shellcode Tespiti
                        if (containsDenseHexArray(line)) {
                            setConsoleColor(12);
                            std::cout << "  [!] [HIGH RISK] Embedded Shellcode / Byte Array Found! (Line " << lineNumber << ")\n";
                            setConsoleColor(7);
                            std::cout << "      File: " << fileName << "\n\n";
                            totalProjectScore += 35;
                            detectedDangersCount++;
                        }

                        // XOR Obfuscation Bypass Tespiti
                        std::string unmaskedPattern;
                        if (scanXORObfuscation(line, unmaskedPattern)) {
                            setConsoleColor(12);
                            std::cout << "  [!] [EVASION BYPASS] Encrypted Pattern Unmasked: " << unmaskedPattern << "\n";
                            setConsoleColor(7);
                            std::cout << "      Loc : " << fileName << " (Line " << lineNumber << ")\n\n";
                            totalProjectScore += 40;
                            detectedDangersCount++;
                        }

                        // Standart Heuristic Veritabani Aramasi
                        for (const auto& item : HEURISTIC_DATABASE) {
                            if (line.find(item.pattern) != std::string::npos) {
                                // Dynamic API'ler icin min risk puani, kritik yapilar icin yuksek risk
                                totalProjectScore += item.weight;
                                detectedDangersCount++;

                                if (item.weight >= 30) {
                                    setConsoleColor(12); // Red
                                    std::cout << "  [!] [HIGH RISK] " << item.description << "\n";
                                }
                                else if (item.weight >= 20) {
                                    setConsoleColor(14); // Yellow
                                    std::cout << "  [?] [MEDIUM RISK] " << item.description << "\n";
                                }
                                else {
                                    setConsoleColor(11); // Cyan
                                    std::cout << "  [*] [LOW RISK] " << item.description << "\n";
                                }

                                setConsoleColor(7);
                                std::cout << "      Pattern: " << item.pattern << " (+ " << item.weight << " Score)\n";
                                std::cout << "      Loc    : " << fileName << " (Line " << lineNumber << ")\n\n";
                            }
                        }
                        lineNumber++;
                    }
                }
            }
        }
    }
    catch (const std::exception& e) {
        setConsoleColor(12);
        std::cout << "  [-] Access restriction: Some files/folders could not be read.\n";
        setConsoleColor(7);
    }

    // RAPORLAMA VE SKOR DEĞERLENDİRME
    setConsoleColor(8);
    std::cout << "  --------------------------------------------------------\n";
    setConsoleColor(15);
    std::cout << "  SCAN SUMMARY & HEURISTIC REPORT:\n";
    setConsoleColor(7);
    std::cout << "  * Scanned Files    : " << scannedFiles << "\n";
    std::cout << "  * Detections Count : " << detectedDangersCount << "\n";
    std::cout << "  * Threat Score     : " << totalProjectScore << " / 100\n\n";

    if (totalProjectScore == 0) {
        setConsoleColor(10); // Green
        std::cout << "  [STATUS: CLEAN] No suspicious patterns or encrypted structures found.\n";
    }
    else if (totalProjectScore < 40) {
        setConsoleColor(10); // Green
        std::cout << "  [STATUS: SAFE / LOW RISK] Standard APIs used, low threat probability.\n";
    }
    else if (totalProjectScore >= 40 && totalProjectScore < 75) {
        setConsoleColor(14); // Yellow
        std::cout << "  [STATUS: SUSPICIOUS] Potentially dangerous functions or obfuscation detected.\n";
    }
    else {
        setConsoleColor(12); // Red
        std::cout << "  [STATUS: DANGEROUS] High threat score! Backdoor or injection behavior likely.\n";
    }

    setConsoleColor(7);
    std::cout << "\n  Press Enter to exit...";
    std::cin.get();
    return 0;
}