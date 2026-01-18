# Dev Log:

This document must be updated daily every time you finish a work session.

## Turbold Gereltod

### Absent until the seventh

### 2026-01-07 - got up to speed with code and project
Naoki explained exactly what we were doing for our project, what has been done, and what the hurdles were.

### 2026-01-08 - Base handshake working 
Got a base handshake working between server.c and client.c

### 2026-01-09 - More research on distributed computing
Researched how to utilize exec, forks, and ssh for the distributed computing.

### 2026-01-12 -> 2026-01-13 - brainstorm how to get multiple calculations running at once
1. Open server and client on host machine.
2. Open multiple terminals (30ish) to ssh into host account
3. Make each machine their part of the regression via the client file
4. When each machine is done kill the terminal.
5. Server machine will be interacting with client machines via sockets to collect parameters to average out. 
made base server.c and client.c files and fixed all headers/structure.

### 2026-01-13 -> 2026-01-13 - Sick
Sick

### 2026-01-14 - get code ssh with execlp and setup make commands for client file
- made changes to how we execlp to access clients with the correct ip addresses.
- set up commands in makefile to allow client files to run a command:
  - clients will need to: fork, exec, exit, parent should wait and then
  - return dimensions from data.txt.

### 2026-01-15 - Networking Tie in.
- Debugged networking issue, including formulating a new efficient/worth-it strategy for data distribution and aggregation.

### 2026-01-15 - cleanup
- cleaned up file structure, user instructions and introduction, and made a test-flow for running our project.
