# Sunflower Pixel Art Gallery

A static 24×24 Pixel Art Gallery Card built in C++ using **Raylib** for the Programming Fundamentals (PF) GUI Assignment.

![Sunflower Pixel Art Gallery Output](output.png)

## Student Details
- **Name:** Imama Mazhar
- **Registration / Roll No:** 260201047
- **Section:** CS07B
- **Card:** CARD 01
- **Artwork:** Sunflower Pixel Gallery (`Nature - Pixel Art`)

## GUI Library Used
- **Raylib 6.2** (statically linked — no extra DLLs required)
- **Compiler:** MinGW-w64 (`g++` bundled with `w64devkit` at `C:\raylib\w64devkit\bin\g++.exe`)

## Files Included
- `main.cpp` — Complete C++ source code using core PF concepts only
- `sunflower.exe` — Pre-compiled standalone Windows executable
- `output.png` — Screenshot of the rendered GUI window
- `README.md` — Project documentation, build instructions, and student details

## Build & Run Command
Compile from the project folder using Raylib's bundled MinGW-w64 `g++`:

```powershell
C:\raylib\w64devkit\bin\g++.exe main.cpp -o sunflower.exe -I"C:\raylib\raylib\src" -L"C:\raylib\raylib\src" -lraylib -lopengl32 -lgdi32 -lwinmm -mwindows
```

Run the compiled program:

```powershell
.\sunflower.exe
```

## Features & PF Concepts Used
- **24×24 Pixel Grid (`int art[24][24]`)** with **9 distinct colors** (codes `0`–`8`, advanced tier).
- **5-Box Card Layout:** Outer Frame, Header Box, Pixel Art Canvas Box, Color Legend & Stats Box, and Footer Box with consistent margins and alignment.
- **Dynamic Color Mapping:** `getPixelColor(int code)` function using a `switch` statement.
- **Dynamic Pixel Counting:** Nested `for` loops scan the 2D array to compute pixel counts per color (`counts[9]`), total cells (`576`), artwork pixels (`268`), and colors used (`9`) at runtime.
- **Color Legend:** Loop-rendered swatches using a 1D string array (`string colorNames[9]`).
- **Allowed PF Constructs Only:** Variables, `string`, 1D & 2D arrays, loops, `if`, `switch`, and a simple helper function (no OOP/classes, custom structs, pointers, recursion, or advanced STL containers).
