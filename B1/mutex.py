# import threading
# import time
# import random

# # Shared buffer
# buffer = []
# buffer_size = 5

# # Semaphores and mutex
# empty = threading.Semaphore(buffer_size)  # Counts empty slots
# full = threading.Semaphore(0)             # Counts filled slots
# mutex = threading.Lock()                  # Ensures mutual exclusion

# # Producer function
# def producer():
#     for i in range(10):
#         item = random.randint(1, 100)
#         empty.acquire()      # Wait if buffer is full
#         mutex.acquire()      # Enter critical section
#         buffer.append(item)
#         print(f"Producer produced: {item} | Buffer: {buffer}")
#         mutex.release()      # Exit critical section
#         full.release()       # Signal that item is produced
#         time.sleep(random.uniform(0.5, 1.5))

# # Consumer function
# def consumer():
#     for i in range(10):
#         full.acquire()       # Wait if buffer is empty
#         mutex.acquire()      # Enter critical section
#         item = buffer.pop(0)
#         print(f"Consumer consumed: {item} | Buffer: {buffer}")
#         mutex.release()      # Exit critical section
#         empty.release()      # Signal that space is available
#         time.sleep(random.uniform(0.5, 1.5))

# # Main function
# if __name__ == "__main__":
#     t1 = threading.Thread(target=producer)
#     t2 = threading.Thread(target=consumer)

#     t1.start()
#     t2.start()

#     t1.join()
#     t2.join()

#     print("\n✅ All items produced and consumed successfully.")
















import threading
import random
import time

buffer=[]
buffer_size=5

empty=threading.Semaphore(buffer_size)
full=threading.Semaphore(0)
mutex=threading.Lock()

def producer(producer_id : int=1 ,iteams_n: int=10):
    for i in range(iteams_n):
        iteam=random.randint(1,100)
        empty.acquire()
        try:
            with mutex:
                buffer.append(iteam)
                print(f"p {producer_id} produced {iteam} /buffer: {buffer}")
        finally:
            full.release()
        time.sleep(random.uniform(0.2,0.8))


def consumer(consumer_id : int=1 ,iteams_n: int=10):
    for i in range(iteams_n):
        iteam=random.randint(1,100)
        full.acquire()
        try:
            with mutex:
                buffer.pop(0)
                print(f"p {consumer_id} consumed {iteam} /buffer: {buffer}")
        finally:
            empty.release()
        time.sleep(random.uniform(0.2,0.8))
   

if __name__=="__main__" :
    p_thread=threading.Thread(target=producer,args=(1,10))
    c_thread=threading.Thread(target=consumer,args=(1,10))
      
    p_thread.start()
    c_thread.start()

    p_thread.join()
    c_thread.join()
    print("completed")
