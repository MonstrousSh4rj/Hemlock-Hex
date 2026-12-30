<p align="center">
  <img src="hemlock.png" width="100%" alt="Hemlock Hex — a detective follows a red thread through a rain-soaked city">
</p>

<p align="center"><strong>A detective’s notebook for the terminal</strong><br>
Record what you saw. Connect the clues. Decide what to investigate next.</p>

<p align="center">
  <a href="#the-midnight-archive">Case walkthrough</a> ·
  <a href="#run-hemlock-hex">Build and run</a> ·
  <a href="#inside-the-code">Class diagram</a> ·
  <a href="Guide.txt">Viva guide</a>
</p>

## The Midnight Archive

Noor saw a courier leave through the East Gate. Later, someone found a key under a bench by that gate. **Did the courier drop it?**

![Console output listing three connections, with a companion diagram showing the courier and Key 17 both linked to the East Gate](case-board.png)

The two clues share a location. Nothing yet ties the key to the courier. In Hemlock Hex, you decide which connections the evidence supports.

The left panel shows output from a fictional case entered in the program. The right panel illustrates those same arrows. The app runs in a text console and starts with no preloaded cases.

### Follow a clue

| In the investigation menu | What to do |
| --- | --- |
| **1 · Add record** | Enter a victim, suspect, witness, piece of evidence, location, observation or event. Each gets an ID. |
| **3 · Connect clues** | Enter two IDs and a label such as `found near`. The first ID is the starting point. |
| **4 · View arrows** | Enter `0` for every connection or a single ID to follow one lead. |
| **7 · Event timeline** | Review events in time order. The record IDs stay the same. |
| **8 · Unconnected records** | Find notes and clues that still have no links. |
| **9 · Save and return** | Save the case locally and return to the opening menu. |

## Run Hemlock Hex

Use a C++11 compiler or newer. From a terminal with Git and g++ installed, run

```sh
git clone https://github.com/MonstrousSh4rj/Hemlock-Hex.git
cd Hemlock-Hex
g++ -std=c++11 main.cpp HemLockHex.cpp -o HemLockHex
./HemLockHex
```

**Windows** · Run `HemLockHex.exe`. In Visual Studio, add [main.cpp](main.cpp), [HemLockHex.cpp](HemLockHex.cpp) and [HemLockHex.h](HemLockHex.h) to a C++ console project.

Choose **1** to open a new case in a free slot, or **2** to resume a saved one. Each of the nine slots holds up to 60 records and 120 connections. Saves are plain text in the working folder and excluded from Git. Use fictional data.

## Inside the code

[![Eight classes and their relationships, from CaseFile ownership to the shared Record base of Event](class-map.png)](HemlockHex-Diagram.pdf)

[Open the full-resolution PDF](HemlockHex-Diagram.pdf) · [Read the OOP lab guide](Guide.txt)

- **One event, one identity.** Virtual inheritance lets an event carry both a time and a place while sharing a single record ID.
- **Two ways to view the same evidence.** The case owns the records. The timeline sorts pointers to events, keeping every connection intact.
- **An edit you can undo.** A deep copy preserves the original note until you decide whether to keep your changes.
