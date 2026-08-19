🧮 Calculator

A cross-platform calculator application built with C++, Qt Quick (QML) and CMake.

The project combines a C++ application layer with a QML-based graphical interface and is available as releases for Windows and Android.

✨ Features

* ➕ Addition
* ➖ Subtraction
* ✖️ Multiplication
* ➗ Division
* 🔢 Decimal number support
* 🧹 Clear functionality
* 🖥️ Windows version
* 📱 Android version

🛠️ Built With

* C++ — application logic
* Qt 6 / Qt Quick — graphical interface
* QML — UI
* CMake — project configuration and build system

📁 Project Structure



C++ Backend

calculator.cpp and calculator.h contain the calculator’s core functionality and operations.

QML Interface

main.qml defines the application’s graphical interface using Qt Quick.

Application Entry Point

main.cpp initializes the Qt application and connects the application logic with the QML interface.

📦 Releases

Pre-built versions are available in the GitHub Releases section.

Supported Platforms

Platform	Status
🪟 Windows	✅ Available
🤖 Android	✅ Available

Download the latest release →

🚀 Building From Source

Requirements

* Qt 6
* C++17 compatible compiler
* CMake
* Qt Quick

Using CMake

Clone the repository:

git clone https://github.com/Stlightz/Calculator.git
cd Calculator

Configure the project:

cmake -S . -B build

Build:

cmake --build build

Qt Creator

The project can also be opened directly in Qt Creator.

1. Open the project.
2. Select a configured Qt Kit.
3. Configure CMake.
4. Build the project.
5. Run the application.

   Prewiew:

<img width="960" height="1280" alt="5267252312072198088 (1)" src="https://github.com/user-attachments/assets/08f5e8d8-ee5e-491d-8e70-e55add527a91" />


🎯 About the Project

Calculator is a small cross-platform project created to practice C++ development with Qt Quick.

The main goal of the project is to explore how a C++ application can be combined with a QML interface and packaged for multiple platforms.

🔮 Future Improvements

Possible improvements include:

* Calculation history
* Keyboard input
* Additional mathematical operations
* Expression parsing
* UI animations
* Dark/light themes
* Unit tests

📄 License

See the repository for license information.

⸻

Author

Stlightz

GitHub
