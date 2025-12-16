# Online Food Delivery Order Scheduling Simulation

## Project Overview
This project simulates an automated order management system for an online food delivery platform. It addresses the challenge of optimizing order processing times by applying Operating System (OS) CPU scheduling algorithms to real-world delivery scenarios. The goal is to minimize customer waiting time and improve overall system efficiency.

## Key Features
- **Multi-Algorithm Simulation**: Implements three distinct scheduling strategies to handle incoming orders:
    - **First Come First Serve (FCFS)**: Processes orders strictly in the sequence they arrive.
    - **Shortest Job First (SJF)**: Prioritizes orders with the shortest preparation time (Non-preemptive).
    - **Priority Scheduling**: Prioritizes orders based on urgency (e.g., Express vs. Normal delivery).
- **Performance Analytics**: Calculates critical metrics such as **Average Waiting Time** and **Average Turnaround Time** for each algorithm.
- **Automated Benchmarking**: Includes an integrated comparison engine that dynamically evaluates all algorithms and identifies the most efficient strategy for a given batch of orders.
- **Dynamic Resource Management**: Utilizes dynamic memory allocation (`malloc`) to efficiently handle varying volumes of order data.

## Usage

### Compilation
```bash
gcc -std=c11 -O2 -o scheduler scheduler.c
```

### Execution
Run with an input file containing order details:
```bash
./scheduler orders.txt
```

## Input Format
The input file (`orders.txt`) should follow this structure:
1.  Number of orders ($n$)
2.  $n$ lines containing: `Arrival_Time` `Preparation_Time` `Priority`
    - *Priority*: 0 (Express), 1 (Normal)
