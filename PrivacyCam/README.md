# 🛡️ Privacy-Preserving Smart Surveillance (C++)

A real-time computer vision application that detects faces (frontal and profile) and automatically blurs them to protect identity. Built with **C++** and **OpenCV** for high-performance, low-latency processing suitable for edge devices.

## 🚀 Features
- **Real-Time Privacy Protection:** Instantly blurs faces in live video feeds to comply with GDPR/privacy laws.
- **Multi-Angle Detection:** Uses cascaded classifiers to detect both frontal and profile (side-view) faces.
- **High Performance:** Written in C++ for maximum FPS (frames per second) and memory efficiency.
- **Lighting Adaptive:** Includes histogram equalization to function in low-light environments.

## 🛠️ Tech Stack
- **Language:** C++ (ISO C++14 Standard)
- **Library:** OpenCV 4.x
- **IDE:** Visual Studio 2022

## ⚙️ Installation & Setup

Since this project uses C++, you need to link OpenCV manually.

1. **Clone the repository**
   ```bash
   git clone [https://github.com/YOUR-USERNAME/privacy-preservation-cam.git](https://github.com/YOUR-USERNAME/privacy-preservation-cam.git)

2.Prerequisites

-Install Visual Studio 2022 with "Desktop development with C++".

-Download and extract OpenCV 4.x to C:\opencv.

3.Configure the Project

-Open PrivacyCam.sln in Visual Studio.

-Right-click Project > Properties > C/C++ > General > Additional Include Directories: C:\opencv\build\include

-Linker > General > Additional Library Directories: C:\opencv\build\x64\vc16\lib

-Linker > Input > Additional Dependencies: opencv_world4100d.lib (Check your version)

4.Run

-Press F5 or click the Green "Local Windows Debugger" button.

⚠️ Note on File Paths
The code currently uses absolute paths for the XML models. Before running, open PrivacyCam.cpp and update frontPath and profilePath to match your local OpenCV installation location.