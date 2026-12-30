# Hemlock Hex

A C++ detective notebook for an OOP lab. Create a case, record observations, and connect two records with a labeled arrow. The timeline sorts events while preserving the IDs used by the arrows.

## Build and run

Use a C++11 compiler or newer. From the repository root, run

```sh
g++ -std=c++11 main.cpp HemLockHex.cpp -o HemLockHex
./HemLockHex
```

On Windows, run `HemLockHex.exe`. In Visual Studio, add both source files and `HemLockHex.h` to a console project.

## Start an investigation

1. Choose **1** and select an empty slot from 1 to 9.
2. Use **1** to add each person, piece of evidence, location, observation or event.
3. Choose **3** and enter two record IDs and a relationship.
4. Choose **4**, then **0**, to see all arrows. Choose **7** for the timeline.
5. Choose **9** to save and return. Select **2** on the opening menu to reopen a case.

Each case supports 60 records and 120 arrows. Saves contain plain text in the working directory and are excluded from Git. Use fictional case data.

[Class diagram and program flow](HemlockHex-Diagram.pdf) · [Lab and viva guide](Guide.txt)
