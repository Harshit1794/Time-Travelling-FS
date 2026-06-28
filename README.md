# Time Travelling File System

COL106 Long assignment
BY:
 -- Harshit Singh
 -- 2024EE10777


## Project Structure

time_travel_fs-final/
-- main.cpp
-- FileSystem.cpp
-- FileSystem.hpp
-- DataStructures.cpp
-- DataStructures.hpp
-- compile.sh
-- README.md
-- compile.sh
-- timefs

--------------------------------------

## Features & Commands:

### Core File Operations:

`CREATE <filename>` : Create a new file with a root snapshot (ID 0). throws error if file already exists with same name
`READ <filename>` : Show the content of the file’s active version.
`INSERT <filename> <text>` : Append text to the file. Creates a new version if active node is a snapshot, else edits in place. 
`UPDATE <filename> <text>` : Replace the file content (same versioning rules as `INSERT`).
`SNAPSHOT <filename> <message>` : Mark the active version as an immutable snapshot and store a message. message is optional. If no message is provided, it will show "'SNAPSHOT <filename>'" by default in place of message 
on snapshotting same unedited live version, it just changes its time stamp
on snapshotting same unedited live version with a new message, it just changes its time stamp and message


`ROLLBACK <filename> [versionID]` : Switch the active version. If no ID is given, go to the parent version. Rollback doesn't delete any version, but on using HISTORY command, it won't actively display versions post the rollback version. If no version ID is given, it goes back to previous version available
`HISTORY <filename>` : List all snapshots on the path from the active node back to the root.

### System-Wide Analytics:
`RECENT FILES <num>` Show the most recently modified files (up to `<num>`)
`BIGGEST TREES <num>` Show the files with the largest number of versions (snapshots)(up to `<num>`)

### Exit:
`EXIT`– Quit the program

------------------------------------------

## 🛠️ Compilation

#Compiling and running the program:
on windows, use this command in terminal and opening terminal in folder:
``g++ -std=c++17 main.cpp FileSystem.cpp DataStructures.cpp -o timefs.exe``

or
run the compile.sh script for linux terminal

##FOR LINUX :
``chmod +x compile.sh``
``./compile.sh``
``./timefs``




## Few good points:
Multi word messages are allowed for `INSERT`, `UPDATE`, and `SNAPSHOT`.  
Throws error if file doesn't exist for: `READ`, `INSERT`, `UPDATE`
Throws error if version ID is not found





## example:
CREATE file1
INSERT file1 Hello World
SNAPSHOT file1 First save
UPDATE file1 NewContent
ROLLBACK file1
HISTORY file1
RECENT FILES 5
BIGGEST TREES 3
EXIT