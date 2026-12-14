OS AND CN LAB FILES — ORIGINAL STYLE
=====================================

These programs follow the structure and content visible in the supplied
lab photographs. Only apparent compile/runtime mistakes were corrected.

OPERATING SYSTEMS
OS_01_named_fifo_array.c       Two FIFOs; child sends array; parent finds maximum.
OS_02_unnamed_pipe_array.c     Two unnamed pipes; child sends array; parent sorts it.
OS_03_fifo_rittam.c            Writes a string to /tmp/rittam.
OS_04_fifo_send.c              Sends a string through /tmp/abc.
OS_05_fifo_read.c              Reads a string from /tmp/abc.
OS_06_message_queue_send.c     Sends message type 12.
OS_07_message_queue_receive.c  Receives message type 12 and removes queue.
OS_08_shared_memory_write.c    Writes data to shared memory.
OS_09_shared_memory_read.c     Reads data from shared memory.
OS_10_threads.c                Creates three threads.
OS_11_mutex.c                  Uses a mutex with two threads.

COMPUTER NETWORKS
CN_01_server.c                 TCP server; sends "hello jec".
CN_02_client.c                 TCP client; receives server message.

COMPILE
Ordinary OS program:
    gcc filename.c -o output

Thread programs:
    gcc OS_10_threads.c -o threads -pthread
    gcc OS_11_mutex.c -o mutex -pthread

TCP:
    gcc CN_01_server.c -o server
    gcc CN_02_client.c -o client

Run the server first, then the client in another terminal.

CORRECTIONS MADE
- FIFO /tmp/rittam uses O_WRONLY because it writes to the FIFO.
- Added input for the /tmp/rittam string, which was missing in the photo.
- Fixed the two-pipe success test to check both pipe() calls.
- Added string initialization/termination before printing received text.
- Corrected obvious array/index and message-queue structure syntax issues.
- Added the missing mutex lock/unlock around the second thread's critical section.
- Used the same TCP port (4000) on server and client.
- The photographed pthread examples use sleep(1); this is retained to
  stay close to the lab code rather than redesigning the programs.

NOTES
- Some screenshots show code that is incomplete or contains ambiguous
  details. This set keeps the visible program structure and does not add
  unrelated functionality.
- The pthread functions are kept close to the photographed style. For
  strict modern C portability, thread functions should use the signature
  void *function(void *arg), and threads should be joined.
