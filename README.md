# Multi-counter-billing-queue-system

# Multi-Counter Billing Queue System (C & C++)

A console-based **Multi-Counter Billing Queue System** implemented in **C** and **C++** that simulates supermarket or retail checkout counters using **FIFO (First-In, First-Out)** queues and smart load-balancing routing.

---

## Overview

In busy retail stores, inefficient counter allocation leads to long wait times and uneven workloads across cashiers. This project dynamically assigns arriving customers to the optimal billing counter based on queue length and pending item count, processes customers in FIFO order, and tracks real-time counter metrics including queue size, pending items, and total revenue.

---

## Key Features

- **Smart Load-Balancing Routing:** Routes each arriving customer to the counter with the fewest customers waiting; if tied, selects the counter with fewer total pending items.
- **FIFO Queue Processing:** Serves customers strictly in First-In, First-Out order at each individual counter.
- **Real-Time Counter Tracking:** Tracks active queue length, pending item count, waiting customer order, and cumulative revenue per counter.
- **Capacity Handling:** Detects full queues in the C circular-array implementation and alerts when all counters reach maximum capacity.
- **Dual Implementations:** Provided in both C (using circular array queues and `struct`) and C++ (using `std::queue`, `std::vector`, and object-oriented classes).

---

## Architecture & Working

1. **Customer Arrival & Routing:**
   - A new `Customer` arrives with an ID, name, item count, and bill amount.
   - The system scans all active `BillingCounter` instances and picks the one with the minimum queue size (tie-breaker: lowest `totalItems` / `pendingItems`).
2. **Queue Management (`FIFO`):**
   - **C Implementation:** Uses fixed-size circular arrays (`front`, `rear`, `count`) per counter for $O(1)$ enqueue and dequeue operations.
   - **C++ Implementation:** Uses `std::queue<Customer>` encapsulated inside a `BillingCounter` class managed by `MultiCounterBillingSystem`.
3. **Billing & Status Reporting:**
   - Serving a customer dequeues the front customer, subtracts their items from pending items, and adds their bill amount to the counter's total revenue.
   - Displays a live status dashboard showing waiting queues and revenue across all counters.

---

## Project Structure

```text
multi-counter-billing-system/
├── billing_queue.c     # C implementation using circular array queues and structs
├── billing_queue.cpp   # C++ implementation using STL (queue, vector) and OOP
└── README.md           # Project documentation
