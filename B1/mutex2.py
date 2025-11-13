"""
Title: Synchronization Using Mutex and Semaphore
Problem: Producer-Consumer (bounded buffer) using semaphores + mutex

This program demonstrates thread synchronization using:
- empty semaphore (counts empty slots)
- full semaphore (counts filled slots)
- mutex (Lock) to protect the shared buffer

Single producer and single consumer produce/consume N items each.
"""

import threading
import time
import random

# Configuration
BUFFER_SIZE = 5      # maximum items buffer can hold
ITEMS_PER_THREAD = 10

# Shared buffer and synchronization primitives
buffer = []
empty = threading.Semaphore(BUFFER_SIZE)  # available empty slots
full = threading.Semaphore(0)             # available filled slots
mutex = threading.Lock()                  # protects buffer access

def producer(producer_id: int = 1, n_items: int = ITEMS_PER_THREAD) -> None:
    """Producer: produces n_items and appends them to the buffer."""
    for i in range(n_items):
        item = random.randint(1, 100)
        empty.acquire()             # wait for an empty slot
        try:
            with mutex:             # enter critical section
                buffer.append(item)
                print(f"[P{producer_id}] produced {item} | Buffer: {buffer}")
        finally:
            # Always signal that an item is available even if something inside fails
            full.release()
        time.sleep(random.uniform(0.2, 0.8))

def consumer(consumer_id: int = 1, n_items: int = ITEMS_PER_THREAD) -> None:
    """Consumer: consumes n_items from the buffer."""
    for i in range(n_items):
        full.acquire()              # wait for an available item
        try:
            with mutex:             # enter critical section
                item = buffer.pop(0)
                print(f"[C{consumer_id}] consumed {item} | Buffer: {buffer}")
        finally:
            # Always signal that a slot is free even if something inside fails
            empty.release()
        time.sleep(random.uniform(0.2, 0.8))

if __name__ == "__main__":
    # Create threads
    p_thread = threading.Thread(target=producer, args=(1, ITEMS_PER_THREAD))
    c_thread = threading.Thread(target=consumer, args=(1, ITEMS_PER_THREAD))

    # Start threads
    p_thread.start()
    c_thread.start()

    # Wait for both to finish
    p_thread.join()
    c_thread.join()

    print("\n✅ All items produced and consumed successfully.")


