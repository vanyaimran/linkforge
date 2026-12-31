# Software Engineering Model and Process

## 1. Development Model

LinkForge follows an incremental development approach.
The application is divided into smaller functional components
that can be implemented, tested and integrated individually.

This approach allows us to identify communication and
synchronization problems before integrating the complete system.

## 2. Requirement Analysis

The main requirements of the project are:

- Create three Linux child processes.
- Transfer data using anonymous pipes.
- Store processed data in shared memory.
- Synchronize processes using POSIX semaphores.
- Display process IDs and execution events.
- Handle invalid input and release allocated resources.

## 3. System Design

The system consists of a parent process and three child
processes working together to complete a text processing task.

| Component | Responsibility |
|-----------|----------------|
| Parent | Creates processes and manages resources |
| Process 1 | Receives and forwards input |
| Process 2 | Processes and stores text |
| Process 3 | Reads and analyses text |

## 4. Implementation Increments

| Increment | Functionality |
|-----------|---------------|
| 1 | Linux process creation using fork() |
| 2 | Communication using anonymous pipes |
| 3 | Shared memory implementation using mmap() |
| 4 | Synchronization using POSIX semaphores |
| 5 | Graphical interface integration |
| 6 | Testing and error handling |

## 5. Testing

The application was tested for:

- Normal text input
- Empty input
- Multiple spaces
- Maximum input length
- Numbers and punctuation
- Correct execution dependencies
- Independent concurrent runs

Automated tests are available in test.py.

## 6. Scope Revision

The original proposal included a broader workflow management
system. Following instructor feedback, the scope was reduced
to focus on interprocess communication and synchronization.

The revised implementation demonstrates a connected workflow
using actual Linux processes, pipes, shared memory and semaphores.

## 7. Maintenance

The source code is maintained using GitHub version control.
Future changes can be tracked through commits, branches
and pull requests.
