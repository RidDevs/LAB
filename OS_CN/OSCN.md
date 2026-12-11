OS AND CN LAB PROGRAMS — QUESTION / FILE INDEX
================================================

All C source files begin with a block comment containing the question
that the program is intended to answer.

COMPUTER NETWORKS (CN)
----------------------
CN-01. TCP socket server: bind to 127.0.0.1:4000, listen, accept and send "hello jec".
      Answer file: CN_01_server.c

CN-02. TCP socket client: connect to 127.0.0.1:4000, receive and display the server message.
      Answer file: CN_02_client.c

OPERATING SYSTEMS (OS)
----------------------
OS first PROGRAMS
=================

OS1_fork.c
Demonstrate process creation using fork() with output from parent
and child processes.

OS2_pipe.c
Demonstrate unnamed-pipe IPC: child writes "hello" and parent reads
and displays it.

OS3_wait.c
Demonstrate process synchronization using fork() and wait(), with
the parent waiting for the child to finish.

OS-01. Use two named FIFOs and fork() for child-to-parent array transfer;
      parent sorts the array, finds its maximum and sends it back.
      Answer file: OS_01_named_fifo_array_max.c

OS-02. Use two unnamed pipes and fork() for child-to-parent array transfer;
      parent bubble-sorts the array, finds its maximum and sends it back.
      Answer file: OS_02_unnamed_pipe_array_max.c

OS-03. Create /tmp/rittam and write a user-entered string to the named FIFO.
      Answer file: OS_03_fifo_rittam_writer.c

OS-04. Create /tmp/abc and send a user-entered string through the FIFO.
      Answer file: OS_04_fifo_sender.c

OS-05. Read and display a string received from /tmp/abc.
      Answer file: OS_05_fifo_receiver.c

OS-06. Send a message of type 12 using a System V message queue.
      Answer file: OS_06_message_queue_sender.c

OS-07. Receive a type-12 System V message and remove the queue.
      Answer file: OS_07_message_queue_receiver.c

OS-08. Create and attach System V shared memory; write a string into it.
      Answer file: OS_08_shared_memory_writer.c

OS-09. Attach to the same shared-memory segment and display its contents.
      Answer file: OS_09_shared_memory_reader.c

OS-10. Create three POSIX threads that print messages and modify a shared variable.
      Answer file: OS_10_pthreads_basic.c

OS-11. Demonstrate mutual exclusion using a pthread mutex and two threads.
      Answer file: OS_11_pthreads_mutex.c

BUILD / RUN NOTES
-----------------
Compile ordinary programs:
    gcc filename.c -o program

Compile pthread programs:
    gcc filename.c -o program -pthread

For the TCP socket pair, run the server first in one terminal:
    gcc CN_01_server.c -o server
    ./server
Then run the client in another terminal:
    gcc CN_02_client.c -o client
    ./client

For FIFO sender/receiver programs, run the receiver in one terminal and
the sender in another. A FIFO open for reading or writing normally waits
until the other side opens it.

For the message queue pair, run the receiver and sender in separate
terminals. The sender and receiver use key 1234 and message type 12.
The receiver removes the queue after receiving the message.

For shared memory, run the writer first and then the reader. Both use
key 1234. The shared-memory segment may remain in the system after the
programs exit; remove it manually with ipcrm -m SHMID if required.

NOTES ON TRANSCRIPTION
----------------------
The files were reconstructed from the supplied lab-screen photographs.
Repeated photographs of the same unnamed-pipe/bubble-sort program were
combined into one source file.

A few apparent mistakes in the photographed code were corrected so the
programs are usable:
- TCP port is set with htons(4000).
- Successful pipe() calls are checked against -1.
- The /tmp/rittam FIFO writer uses O_WRONLY (the photograph showed
  O_RDONLY followed by write(), which is inconsistent).
- FIFO and pipe descriptors are closed, and child processes are joined.
- Pthread functions use the standard void *function(void *) signature;
  pthread_join() is used, and the mutex example locks around both
  shared-variable updates.

The photos do not show a complete separate receiver for /tmp/rittam,
so only the writer shown/implied by that photo is included.
