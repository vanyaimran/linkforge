# LinkForge

A C++ based Linux Interprocess Communication and Synchronization System.

## Course Information

- University: Beaconhouse National University
- Course: Operating Systems Lab (LAB-217)
- Semester: Fall 2026
- Instructor: Muhammad Nauman Abdul Rauf

## Group Members

| Name | Registration Number |
|------|---------------------|
| Waniya Imran | F2024-0921 |
| Awais Khalid | F2024-1034 |

## Project Overview

LinkForge demonstrates how independent Linux processes
communicate and synchronize while performing a common task.

The application accepts text from the user and passes it
through three child processes. Each process performs a
specific operation and displays its execution status.

## Project Objectives

- Implement interprocess communication using Linux system calls.
- Create and manage multiple child processes.
- Exchange data through pipes and shared memory.
- Synchronize processes using POSIX semaphores.
- Display process execution through a graphical interface.

## Workflow

1. The user enters a sentence.
2. Process 1 receives and forwards the original text using pipes.
3. Process 2 converts the text to uppercase, normalizes spaces
   and stores it in shared memory.
4. Process 3 reads the processed text and calculates statistics.
5. Semaphores coordinate access to shared memory.
6. The interface displays process IDs, execution events and results.

## Operating Systems Concepts

- Process creation using fork()
- Anonymous pipes using pipe()
- Shared memory using mmap()
- POSIX semaphores
- Process synchronization
- Concurrent execution
- Process termination and resource cleanup using waitpid()

## Technologies Used

| Technology | Purpose |
|------------|---------|
| C++ | Core OS implementation |
| Linux | Execution environment |
| Python | Local server and automated testing |
| HTML/CSS/JavaScript | User interface |
| GitHub | Version control |

## Project Structure

| File | Description |
|------|-------------|
| linkforge.cpp | Process creation, IPC and synchronization |
| server.py | Connects the interface with C++ |
| index.html | Graphical user interface |
| run.sh | Compilation and execution script |
| test.py | Automated testing |
| example.txt | Sample execution output |
| START_LinkForge.bat | Windows launcher |
| START_HERE.txt | Setup instructions |

## Requirements

- Ubuntu Linux or Windows with WSL
- G++ compiler
- Python 3.8 or later
- Web browser

## How to Run

On Linux, execute:

    bash run.sh

On Windows with WSL, double-click START_LinkForge.bat.

Open the following address in a browser:

    http://127.0.0.1:8765

## Testing

After compilation, execute:

    python3 test.py

The tests cover input validation, text processing,
process identification, synchronization and concurrent runs.

## Project Scope

Following instructor feedback, the project focuses on the
IPC and synchronization core of the original proposal.
A fixed three-process workflow demonstrates communication
and coordinated execution using actual Linux processes.
