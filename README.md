# Operating Systems Laboratory

A collection of laboratory assignments, practical exercises, shell scripts, and C programming projects completed as part of the B.Sc. in Computer Engineering at **Iran University of Science and Technology (IUST)**.

## Overview

This repository contains practical exercises covering fundamental and intermediate concepts in Operating Systems. The assignments focus on Linux-based development, shell scripting, process management, system calls, and CPU scheduling algorithms. The exercises provide experience with operating system concepts through Bash scripting and C programming in a Linux/POSIX environment.

## Technical Topics

The repository covers the following operating system concepts:

- **Linux and Shell Scripting:** Bash commands, scripts, positional arguments, and arithmetic operations.
- **Process Management:** Process creation and execution using system calls such as `fork()` and `getpid()`.
- **C Programming:** System-level programming and interaction with operating system interfaces.
- **CPU Scheduling:** Implementation and analysis of FCFS, Shortest Job First (SJF), Priority Scheduling, and Round Robin algorithms.
- **Command-Line Programming:** Handling user input, arguments, and file operations.
- **Operating Systems Fundamentals:** Practical exploration of concepts introduced in the laboratory sessions.

## Development Environment

The projects are primarily designed for a **Linux/POSIX environment** and use the following tools:

- **Operating System:** Linux or a compatible environment (WSL / Linux Virtual Machine).
- **Shell:** Bash.
- **Programming Language:** C.
- **Compiler:** GCC.
- **System Interfaces:** POSIX APIs, including process-management functions.

**Note:** Programs using POSIX system calls, such as `fork()`, are not directly compatible with native Windows console environments. A Linux environment, virtual machine, or WSL is recommended.

The repository does not contain a unified build system. Each exercise is independent and should be compiled or executed separately.

### 1. Running Shell Scripts

For example, to execute the shell arithmetic exercise:

```bash
bash HWs/7/1a.sh 3 5
```

### 2. Compiling C Programs

To compile the FCFS scheduling implementation:

```bash
gcc -std=c99 -Wall -Wextra HWs/12/FCFS.c -o fcfs
```

Run the compiled program:

```bash
./fcfs
```

The program prompts for the number of processes and their service times, then calculates waiting times, turnaround times, and average waiting time.

### 3. General Instructions

1. Navigate to the desired laboratory directory.
2. Review the corresponding PDF report and source code.
3. Check required command-line arguments and input formats.
4. Compile C programs using GCC with appropriate compiler flags.
5. Execute shell scripts using Bash.
6. Follow the instructions and assumptions specified in each experiment.

**Important:** Different assignments may have different input requirements and execution assumptions. Always inspect the source code and accompanying documentation before running an experiment.

## Repository Notes

- Laboratory reports include Persian explanations and screenshots from the original working environment.
- Shell scripts and C programs are provided as educational exercises.
- Scheduling implementations may use different assumptions and input conventions; compare their results with consideration of those differences.
- Existing executable files, if any, are historical artifacts. Recompile from source when reproducing an experiment.

## Instructor

Dr. Reza Entezari-Maleki
