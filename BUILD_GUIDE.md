# Quick Build & Run Guide - Plotify Qt

## ⚡ Fast Track (5 minutes)

### Windows with Qt Creator (Easiest)

1. **Install Qt** (if not already installed)
   - Download: https://www.qt.io/download
   - Choose: Qt 6.x, MinGW or MSVC compiler
   - Install to default location

2. **Open Project**
   - Launch Qt Creator
   - File → Open File or Project
   - Select: `PlotifyQt.pro`

3. **Build & Run**
   ```
   Press: Ctrl+B (build) → Ctrl+R (run)
   ```
   Done! ✅

### Windows Command Line (No IDE)

```powershell
# Install Qt if not available
# Then navigate to project folder

cd PlotifyQt

# Build
qmake PlotifyQt.pro
mingw32-make release

# Run
release\PlotifyQt.exe
```

### Linux / macOS

```bash
# Install Qt
sudo apt-get install qt5-default (Ubuntu/Debian)
brew install qt5 (macOS)

# Build & Run
cd PlotifyQt
qmake PlotifyQt.pro
make
./PlotifyQt
```

---

## 📋 Detailed Build Instructions

### Prerequisites Check

```bash
# Verify Qt is installed
qmake --version
# Should show: QT version X.X.X

# Verify C++ compiler
g++ --version (GCC)
clang --version (Clang)
# Any of gcc, clang, msvc works
```

### Step-by-Step Build (Command Line)

```bash
# 1. Navigate to project
cd "c:\path\to\PlotifyQt"

# 2. Generate makefiles
qmake PlotifyQt.pro -spec win32-g++ CONFIG+=release

# 3. Compile
mingw32-make release
# or: nmake release (for MSVC)
# or: make (Linux/macOS)

# 4. Run
./release/PlotifyQt.exe
# or: ./PlotifyQt (Linux/macOS)

# 5. (Optional) Create installer/distribution
# Copy: release/PlotifyQt.exe → your_distribution_folder
# Copy: plots_db.txt (when created after first run)
```

### Build Configurations

```bash
# Release build (optimized, smaller, faster)
qmake PlotifyQt.pro CONFIG+=release
make release

# Debug build (with debug symbols)
qmake PlotifyQt.pro CONFIG+=debug
make

# Both (default)
qmake PlotifyQt.pro
make
```

---

## 🔧 Compiled Output Structure

After successful build:

```
PlotifyQt/
├── Makefile                    # Build configuration
├── debug/
│   ├── PlotifyQt.exe          # Debug executable
│   └── object_files/
└── release/
    └── PlotifyQt.exe          # Release executable ⭐
```

**Run the release version** for best performance.

---

## ✅ Verification Checklist

After build, verify:

- [ ] Build completed with 0 errors
- [ ] Output: "All".exe binary created
- [ ] Application launches (window appears)
- [ ] Welcome screen displays with 2 buttons
- [ ] Buttons respond to clicks
- [ ] Can select city and navigate dialogs
- [ ] plots_db.txt created in output directory

---

## 🐛 Common Build Issues & Solutions

### Issue: "qmake not found"
**Solution:**
```bash
# Add Qt to PATH
set PATH=%PATH%;C:\Qt\6.x\mingw_x64\bin  (Windows)
export PATH=$PATH:/usr/local/Qt/6.x/bin  (Linux)

# Then try qmake again
qmake --version
```

### Issue: "Qt modules not found"
**Solution:**
- Ensure `PlotifyQt.pro` contains: `QT += core gui widgets`
- In Qt Creator: Project → Build Settings → qmake
- Click "..." → Select correct Qt version

### Issue: "Unknown compiler" (MSVC)
**Solution:**
```bash
# Use MSVC instead of MinGW
qmake PlotifyQt.pro -spec win32-msvc
nmake release
```

### Issue: "C++17 required" error
**Solution:**
- In Qt Creator: Project → Build Settings
- Change: C++ Standard → C++17 or C++20
- Or edit `PlotifyQt.pro` to add: `CONFIG += c++17`

### Issue: Windows DLL dependencies
**Solution:**
```bash
# Qt Framework needs runtime libraries
# Option 1: Ship with Qt DLLs
windeployqt.exe release/PlotifyQt.exe

# Option 2: Install Qt runtime on target machine
# Download from: https://www.qt.io/download
```

### Issue: Build takes too long
**Solution:**
```bash
# Use parallel build
mingw32-make -j4 release
# (4 = number of CPU cores)
```

---

## 🚀 Runtime Requirements

### Minimum System
- Windows 7+ / Linux / macOS 10.12+
- 512 MB RAM free
- 100 MB disk space (for application)

### Qt Runtime
If you're distributing the executable, include:
- Qt5/6 DLLs (Windows)
- Qt5/6 Libraries (Linux)
- Qt5/6 Frameworks (macOS)

**Easy solution:** Use `windeployqt` / `macdeployqt` / `linuxdeployqt`:
```bash
# Copies all required Qt libraries
windeployqt.exe release/PlotifyQt.exe
# Creates: release/platforms/, release/styles/, etc.
```

---

## 📂 Running Without IDE

```bash
# Method 1: Direct execution (if Qt is in PATH)
PlotifyQt.exe
# or
./PlotifyQt

# Method 2: With explicit Qt path
set PATH=C:\Qt\6.x\mingw_x64\bin;%PATH%
PlotifyQt.exe

# Method 3: Create batch script (Windows)
# file: run.bat
@echo off
set PATH=C:\Qt\6.x\mingw_x64\bin;%PATH%
PlotifyQt.exe
pause
```

---

## 🔄 Build from Scratch

If things go wrong:

```bash
# 1. Clean old build
rm -rf debug release *.o Makefile (Linux)
rmdir /S debug release (Windows)

# 2. Regenerate makefiles
qmake PlotifyQt.pro

# 3. Full rebuild
make clean
make

# 4. Run
./release/PlotifyQt
```

---

## 📊 Build Output Example

### Successful Build
```
ProjectName : PlotifyQt
Version : 1.0.0

Running makefiles...
Compiling mainwindow.cpp...
Compiling welcomescreen.cpp...
...
Generating executable: release/PlotifyQt.exe
Build completed successfully: 0 errors, 0 warnings
```

### Ready to Run
```
$ ./release/PlotifyQt
[Application window appears with Plotify welcome screen]
```

---

## 🎯 Qt Version Compatibility

| Qt Version | C++ Standard | Status |
|-----------|-------------|--------|
| Qt 5.12   | C++11/14    | ✓ Works |
| Qt 5.15   | C++14/17    | ✓ Works |
| Qt 6.0+   | C++17       | ✓ Recommended |
| Qt 6.2+   | C++20       | ✓ Works |

**Best choice:** Qt 6.2 or later with C++17

---

## 📦 Creating Standalone Package

For distribution:

```bash
# 1. Build release version
qmake PlotifyQt.pro CONFIG+=release
make

# 2. Deploy dependencies
windeployqt release/PlotifyQt.exe

# 3. Create package folder
mkdir PlotifyQt_Standalone
cp -r release/* PlotifyQt_Standalone/
cp README.md PlotifyQt_Standalone/

# 4. Users run:
# Double-click PlotifyQt.exe in the folder
```

---

## 🆘 Getting Help

1. Check output for error messages
2. Review "Troubleshooting" in README.md
3. Verify Qt is correctly installed
4. Check C++ compiler version
5. Try clean rebuild

**Expected rebuild time:** 30 seconds to 2 minutes (depending on system)

---

**Last Updated:** February 2026  
**Tested on:** Windows 10/11, Ubuntu 20.04+, macOS 12+  
**Qt Versions:** 5.15, 6.0, 6.2+
