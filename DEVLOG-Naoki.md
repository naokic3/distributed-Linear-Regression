# Dev Log:

This document must be updated daily every time you finish a work session.

Naoki Conning

### 2024-01-06 - Started Project, Learning about how distributed computing works.
Created potential files needed for project, and got to researching how I hope to distribute the compute for the regression.

### 2024-01-07 - Worked on Data_Generate files
Completed Data Generation algorithm + writing to file. Currently debugging.

### 2024-01-08 - Finished debug (Data_Generate), started networking component
Completed Data Generation debugging, started to write functions or copy from old lab for server and client handshake, networking setup.

### 2026-01-09 - Working on Server and Client subserver_logic
Continued work on server and client logic. Finished handshake part, researching method to transfer data across the socket quickly.

### 2026-01-10 - Started working on algorithm
Wrote loss, equation, started gradient function.

### 2026-01-11 - Continued work on gradient functions
Continued work on gradient functions. Got algorithm working. 

### 2026-01-12 - Working on distributing to processes within the computer
Started work on communication between pipes, parallel processing.

### 2026-01-13 - Debugging distribution algorithm and adding optimizations
Heavy debugging day for algorithm.c and process.c. Got parallel compute version with no networking working. Optimized algorithm after realizing pipe buffers are max 64kb. Switched to shared memory. Branched off optimization to work on improvements.

### 2026-01-14 - Sick 1/14

### 2026-01-15 - Started actual network distribution process, hooked up to regression (still requires some debugging)
Turo got handshake, client ssh working, I then got data transfer process working. Server reads from file of data and sends a slice to each client. The client reads directly into shared memory and runs regression. Once a client is done, it writes the final weights back to the server to be aggregated at the end.

### 2026-01-16 - Finished up network distribution process.
Project is completed. Debugged, tested, filmed video
