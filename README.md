# Monte Carlo & Trapezoid Integration Pi Estimator
## Project Overview

This project estimates the value of $\pi$ using two different methods:

- **Monte Carlo Simulation**
- **Numerical Integration (Trapezoid Rule)**

The program demonstrates **process-level concurrency** using `fork()` along with **inter-process communication (IPC)** through pipes.

---

## Architecture

The application follows a **parent-worker (worker pool)** architecture:

- 6 total worker processes:
  - 3 workers for **Monte Carlo simulation**
  - 3 workers for **trapezoid rule computation**
- Workers are **persistent** and handle multiple computation rounds
- The program is **non-interactive** (run once, outputs results)

---

## How It Works

### Parent Process
- Dynamically distributes work to workers via pipes
- Sends structured job messages including:
  - computation method
  - workload size
  - required parameters
- Collects results from workers
- Aggregates results over multiple rounds
- Computes:
  - $\pi$ estimate (Monte Carlo)
  - $\pi$ estimate (Trapezoid Rule)
  - Combined estimate

### Worker Processes

#### Monte Carlo Workers
- Generate random points in the unit square
- Count how many fall inside the quarter circle
- Return counts to the parent

#### Trapezoid Rule Workers
- Approximate the integral:

  $f(x) = \sqrt{1 - x^2}$

  over subintervals of $[0,1]$

- Return partial area estimates to the parent

---

## Execution Flow

1. Parent creates worker processes using `fork()`
2. Jobs are distributed through pipes
3. Workers perform computations and send results back
4. Parent aggregates results across multiple rounds
5. Final estimates of $\pi$ are computed and displayed
6. Parent sends termination signals to workers
7. Worker exit statuses are collected

---

## Key Concepts

- **Multi-processing**
- **Pipes for IPC**
- **Worker pool design pattern**
- **Monte Carlo methods**
- **Numerical integration (trapezoid rule)**

---

## Output

At the end of execution, the program prints:

- Monte Carlo estimate of $\pi$
- Trapezoid rule estimate of $\pi$
- Combined estimate
