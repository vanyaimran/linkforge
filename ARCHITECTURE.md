# LinkForge System Architecture

## System Overview

LinkForge uses three Linux child processes to perform
a connected text processing workflow.

## Architecture Diagram

```mermaid
flowchart TD
    A[User Input] --> B[Browser Interface]
    B --> C[Python Local Server]
    C --> D[C++ Parent Process]
    D -->|Pipe 1| E[P1 - Receive Text]
    E -->|Pipe 2| F[P2 - Process Text]
    F -->|Write| G[Shared Memory]
    G -->|Read| H[P3 - Analyse Text]
    F -->|Ready Semaphore| H
    H -->|Copied Semaphore| F
    H -->|Results| C
    C -->|Live Events and Results| B
    D -->|Wait and Cleanup| I[Release Resources]
```

## Process Responsibilities

| Process | Responsibility |
|---------|----------------|
| Parent | Creates pipes, shared memory and child processes |
| P1 | Receives and forwards original text |
| P2 | Converts text to uppercase and normalizes spaces |
| P3 | Reads shared memory and calculates statistics |

## Communication Mechanisms

### Anonymous Pipes

Two pipes transfer text between the parent process,
Process 1 and Process 2.

### Shared Memory

Process 2 writes the processed text into a shared
memory region created using mmap().

### Semaphores

Two POSIX semaphores control execution order.

- ready: Signals that processed data is available.
- copied: Confirms that Process 3 has copied the data.

## Resource Cleanup

The parent waits for all child processes using waitpid(),
destroys the semaphores and releases shared memory.
