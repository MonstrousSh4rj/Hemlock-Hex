<p align="center">
  <img src="hemlock.png" width="100%" alt="Hemlock Hex — a detective follows a red thread through a rain-soaked city">
</p>

<p align="center"><strong>A detective’s notebook for the terminal</strong><br>
Record what you saw. Connect the clues. Decide what to investigate next.</p>

<p align="center">
  <a href="#the-midnight-archive">Case walkthrough</a> ·
  <a href="#run-hemlock-hex">Build and run</a> ·
  <a href="#inside-the-code">Class diagram</a> ·
  <a href="#sample-cases">Sample cases</a> ·
  <a href="#presentation-and-study-materials">Slides and study guides</a>
</p>

## The Midnight Archive

Claire saw a courier leave through the East Gate at 9 PM. Fifteen minutes later, she found Key 17 under a bench near that gate. Jack says the key belongs to the courier. **What did Claire actually see?**

```mermaid
flowchart LR
    C["1 · Claire"] -->|saw| R["2 · Courier"]
    R -->|left through| G["3 · East Gate"]
    K["4 · Key 17"] -->|found near| G
```

This diagram follows the arrows in [the Key 17 sample](key-17.txt). The console displays the same links as text. Both clues point to the gate. Neither establishes who owns the key.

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

## Sample cases

| File | Records | Links | Try this |
| --- | ---: | ---: | --- |
| [Who dropped Key 17?](key-17.txt) | 7 | 3 | Choose **4**, then **3** to isolate the East Gate. Choose **8** to find Jack’s unlinked statement. |
| [Murder at the Mansion](mansion.txt) | 11 | 10 | Choose **4**, then **2** to compare the links involving Ali. |
| [What Happened in Dulvey, Louisiana?](dulvey.txt) | 33 | 44 | Choose **4**, then **1** to follow Jack Baker. Choose **7** for the timeline. |

The Dulvey example contains story spoilers for *Resident Evil 7 biohazard*. Some timestamps are estimates.

Copy one example into the folder where you run the program. Use an unused name from `case1.txt` through `case9.txt` to keep existing saves safe. For example, to use slot 1 on Linux or macOS, run

```sh
cp -n key-17.txt case1.txt
./HemLockHex
```

On Windows, copy the file in File Explorer and rename the copy to `case1.txt` if that slot is free. Choose **2** on the opening menu, then enter the slot number. Saving updates the working copy. The original example stays available for another run.

## Presentation and study materials

| PDF | What it covers |
| --- | --- |
| [Presentation](presentation.pdf) | 16 slides following the Key 17 investigation |
| [Roman Urdu speaker notes](speaker-notes-roman-urdu.pdf) | Three parts covering slides 1–6, 7–11 and 12–16 |
| [Project report](project-report.pdf) | Requirements, class relationships, tests and limitations |

## Inside the code

[![Eight classes and their relationships, from CaseFile ownership to the shared Record base of Event](class-map.png)](HemlockHex-Diagram.pdf)

[Open the full-resolution PDF](HemlockHex-Diagram.pdf) · [Read the OOP lab guide](Guide.txt)

- **One event, one identity.** Virtual inheritance lets an event carry both a time and a place while sharing a single record ID.
- **Two ways to view the same evidence.** The case owns the records. The timeline sorts pointers to events, keeping every connection intact.
- **An edit you can undo.** A deep copy preserves the original note until you decide whether to keep your changes.
