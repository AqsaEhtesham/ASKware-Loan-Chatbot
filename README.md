# ASKware Loan Chatbot

A professional desktop-based application combining an intelligent natural language chatbot (utilizing custom Intersection over Union (IoU) word overlap tokenization) with an administrative loan processing management system in C++.

---

## 📝 Short Description

**ASKware Loan Chatbot** is a console-based application designed to bridge the gap between clients seeking loan information and administrative personnel reviewing applications. It features an interactive conversational bot to guide users through loan details and a full admin interface to approve or reject pending requests.

---

## ⚡ Key Features

- **NLP-Powered Chatbot:** Normalizes, cleans, and tokenizes user input to find the best match in a dialogue corpus using an Intersection over Union (IoU) similarity metric.
- **Interactive Console Interface:** Utilizes `<conio.h>` for real-time keystroke processing, custom ANSI color systems, and terminal layouts.
- **Admin Management Console:** Allows administrators to view all submitted applications and accept or reject them, writing updates to persistent databases.
- **Persistency:** Automatically reads/writes applicant details and status changes to flat-file databases.

---

## 🛠️ Technologies Used

- **Language:** Standard C++17 (specifically utilizing `<filesystem>` and STL containers like `std::set`, `std::vector`, `std::string`).
- **Compiler/Build System:** Microsoft MSVC / MSBuild.
- **Editor Integration:** Visual Studio Code workspace settings.

---

## 📂 Project Structure Overview

```text
ASKware Loan Chatbot-master/
├── .vscode/                               # VS Code configuration
│   ├── tasks.json                         # Custom MSBuild build task
│   └── launch.json                        # MSVC Debugger launch target
├── ASKware Loan Chatbot/                  # Main C++ source root folder
│   ├── include/                           # Header files (.h)
│   │   ├── general_chat_header.h          # NLP, Trim, tokenization, & file loading logic
│   │   └── imgae_file_header.h            # Filesystem directory setup & image copy operations
│   ├── src/                               # Source files (.cpp)
│   │   ├── main.cpp                       # Main entrypoint and UI routing logic
│   │   └── adminpanel.cpp                 # Admin management features (archived)
│   ├── data/                              # Databases and corpus text documents
│   │   ├── 134.txt
│   │   ├── Home.txt
│   │   ├── Utterances.txt
│   │   ├── car.txt
│   │   ├── file_info.txt
│   │   ├── honda 70.txt
│   │   ├── human_chat_corpus.txt
│   │   └── scooter.txt
│   ├── ASKware Loan Chatbot.vcxproj        # Visual Studio Project File
│   └── ASKware Loan Chatbot.vcxproj.filters
├── ASKware Loan Chatbot.sln                # Visual Studio Solution File
├── .gitignore                             # C++ Gitignore settings
├── .gitattributes                         # Git attribute settings
└── README.md                              # Repository documentation
```

---

## ⚙️ Setup & Installation Guide

Follow these step-by-step instructions to get the project running on your local machine:

### 1. Prerequisites & Dependencies
- **Operating System:** Windows (uses `<windows.h>` and `<conio.h>`).
- **Compiler:** [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) (Community, Professional, or Enterprise) with the **Desktop development with C++** workload installed.
- **Editor:** [Visual Studio Code](https://code.visualstudio.com/).
- **VS Code Extension:** Install the official [C/C++ Extension by Microsoft](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools).

### 2. Cloning the Repository
Open your terminal (PowerShell/Command Prompt) and clone the repository:
```bash
git clone https://github.com/your-username/ASKware-Loan-Chatbot.git
cd ASKware-Loan-Chatbot
```

### 3. Open in VS Code
Open the project directory in VS Code:
```bash
code .
```

---

## 🚀 How to Run the Project Locally

### Option A: Using Visual Studio Code (Recommended)
1. Ensure the project is open in VS Code.
2. Open the **Run and Debug** view in the sidebar (shortcut: `Ctrl+Shift+D`).
3. Select **`Run C++ Project (MSVC)`** from the dropdown menu at the top of the pane.
4. Press the green **Play** button (or hit **`F5`**).
5. The application will automatically compile and launch in an external command prompt window.

### Option B: Compiling via Visual Studio Build Tools Command Line
If you prefer to build manually from a Developer Command Prompt:
```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" "ASKware Loan Chatbot.sln" /t:Build /p:Configuration=Release /p:Platform=x64
```
The compiled executable will be generated at:
`x64/Release/ASKware Loan Chatbot.exe`

---

## 🖼️ Screenshots Placeholder
> *Add interactive snapshots of the chatbot dialogs and the administrative dashboard here once running.*

---

## 📈 Future Improvements

- **Cross-Platform Support:** Refactor `<windows.h>` and `<conio.h>` dependencies to support Linux and macOS.
- **Advanced NLP Engine:** Integrate basic machine learning-based semantic matching rather than syntax-based IoU token similarity.
- **SQL Database Integration:** Transition from raw flat-files (`.txt`) to a lightweight SQLite database for robust storage.

---

## 🧑‍💻 Author
- **Your Name** - *Initial Developer* - [GitHub Profile](https://github.com/your-username)

---

## 📄 License
This project is licensed under the MIT License - see the LICENSE file for details.
