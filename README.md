# 🛡️ PreBuild Safety Scanner & Cleaner

An open-source, lightweight security utility designed to detect, analyze, and purge malicious code injections (such as **LuckyWare** and file-infector worms) from project files (`.vcxproj`, `.csproj`, etc.) before compilation.

---

## 🔍 Overview

Source-code-based infections (like *LuckyWare*) target build system configurations (e.g., MSBuild `PreBuildEvent` tags) to inject persistent payloads, shell execution scripts, or process-injection routines into compiled binaries. 

This tool scans project structures statically to flag suspicious XML manipulation, unrecognized network calls, and unauthorized build steps—giving developers full control before hit by execution threats.

---

## ✨ Features

* **Static Code & XML Analysis:** Scans `.vcxproj` and project configurations for unauthorized `PreBuildEvent` and shell commands.
* **Multi-Level Risk Assessment:** Categorizes potential threats into `High`, `Medium`, and `Low` risk levels based on heuristic checks.
* **Automated Cleanup:** Offers clean-up scripts to restore tampered project files safely.
* **Backup & Recovery System:** Built-in **PADI Sub** module ensures original files are backed up before any modifications occur.
* **Zero Binary Distro:** Distributed purely as open-source code to ensure 100% transparency.

---

## 🚀 How to Build & Run

### Prerequisites
* Visual Studio 2022 / C++ or C# Build Tools (depending on your setup)
* Windows 10/11

### Building from Source
1. Clone or download this repository:
   ```bash
   git clone [https://github.com/YOUR_USERNAME/YOUR_REPO_NAME.git](https://github.com/YOUR_USERNAME/YOUR_REPO_NAME.git)
