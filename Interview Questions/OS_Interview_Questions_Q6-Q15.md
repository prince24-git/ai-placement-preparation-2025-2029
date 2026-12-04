# OS Interview Questions - Q6 to Q15

## Q6. Discuss the Process Control Block (PCB).

A Process Control Block is a kernel data structure that stores the information the operating system needs to manage a process. It commonly contains the process ID and state, program counter, CPU registers, scheduling information, memory-management information, accounting data, and open I/O resources. During a context switch, the OS saves the outgoing process's CPU state in its PCB and restores the next process's saved state.

## Q7. What are the process states, and why is each important?

- **New:** The process is being created; the OS prepares its PCB and resources.
- **Ready:** It can run and is waiting for CPU time in the ready queue.
- **Running:** Its instructions are currently executing on a CPU.
- **Waiting/Blocked:** It cannot continue until an event occurs, such as I/O completion or a lock becoming available. It does not need to occupy the CPU while waiting.
- **Terminated/Exit:** Execution has finished or the process has been stopped; the OS can reclaim its resources.

Some systems also use **Ready Suspended** and **Blocked Suspended** when a process is swapped out of main memory. These states help the OS manage memory pressure.

## Q8. What is the difference between deadlock prevention and deadlock avoidance?

**Prevention** places rules on resource use so at least one of the four necessary deadlock conditions can never hold. It is a structural restriction and does not need to predict future resource demands, but it can reduce resource utilization or cause extra waiting.

**Avoidance** examines each resource request and grants it only if the resulting state is safe. It needs information about maximum future resource needs. It is more flexible, but the OS must run a safety check and know those claims.

In short: prevention makes deadlock impossible by design; avoidance allows requests only when a safe completion order remains.

## Q9. Do you know a deadlock avoidance algorithm?

Yes: **Banker's algorithm**, used for systems with multiple instances of resource types. It tracks `Available`, `Allocation`, `Max`, and `Need = Max - Allocation`. For a request, the OS first checks that it is within the process's remaining need and currently available. It tentatively allocates the resources, then runs the safety algorithm: repeatedly find a process whose remaining `Need` fits in the currently available `Work`, assume it finishes, and return its allocation to `Work`. If all processes can finish, the state is safe and the request may be granted; otherwise, roll back and make the process wait.

For a single instance of each resource type, a Resource Allocation Graph with claim edges is another avoidance technique.

## Q10. What are the steps for deadlock prevention?

Deadlock requires all four Coffman conditions at once. Prevention breaks at least one:

1. **Mutual exclusion:** Make a resource sharable where possible, such as read-only files. Some resources, such as a physical printer, cannot be made sharable.
2. **Hold and wait:** Require a process to request all needed resources at once, or require it to release held resources before requesting more.
3. **No preemption:** If a process must wait for a resource, make it release resources it already holds when those resources can safely be taken back.
4. **Circular wait:** Give resource types a total order and require processes to request them only in that order.

Each rule has trade-offs; for example, requesting everything at once can waste resources.

## Q11. What is a semaphore, and why is it important?

A semaphore is a synchronization variable accessed through atomic operations, usually called `wait` (P) and `signal` (V). A counting semaphore can represent several available instances of a resource; a binary semaphore has values 0 or 1. `wait` acquires a unit or blocks, while `signal` returns a unit and may wake a waiter. Semaphores coordinate access to shared resources and order concurrent tasks, helping prevent race conditions.

## Q12. What is the difference between a mutex and a binary semaphore?

Both can help protect a critical section, but their rules differ:

- **Mutex:** Has ownership. The thread that locks it is expected to unlock it.
- **Binary semaphore:** Has a 0/1 count but usually no ownership rule. One thread can signal to wake another thread that waited.

Use a mutex for exclusive ownership of a critical section. Use a semaphore when signaling or coordinating access to one available resource. Exact APIs can vary by OS and library.

## Q13. What is the dining philosophers problem?

Several philosophers alternate between thinking and eating, sharing one fork between each adjacent pair. A philosopher needs both neighboring forks to eat. If everyone picks up one fork and waits for the other, the system can deadlock; unfair scheduling can also cause starvation. Common solutions include ordering forks and acquiring them in that order, using a waiter/arbitrator, or allowing at most `N-1` philosophers to compete at once.

## Q14. What is the readers-writers problem?

It models access to shared data: many readers may read simultaneously, but a writer needs exclusive access. The synchronization policy must protect data while also addressing fairness. A reader-preference solution may starve writers; a writer-preference solution may starve readers. A fair read-write lock or a queue-based policy can prevent one group from waiting indefinitely.

## Q15. What happens if synchronization stops working? Give a real-world example.

Without effective synchronization, concurrent operations can interleave unpredictably, causing race conditions, lost updates, or inconsistent shared data. For example, two bank transactions may both read a balance of Rs. 1,000, independently subtract Rs. 100 and Rs. 200, then write Rs. 900 and Rs. 800. The final balance may become Rs. 800 instead of the correct Rs. 700. A process that crashes while holding a lock can also leave other processes blocked unless the system can detect and recover the lock.
