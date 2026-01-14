# Dev Log:

This document must be updated daily every time you finish a work session.

## Turbold Gereltod

### Absent until the seventh

### 2026-01-07 - regression code
Worked on regression code.

### 2026-01-09 - started Project, Learning about how distributed computing works.
Researched how to utilize ssh for the distributed computing.

### 2026-01-10 - brainstorm how to get multiple calculations running at once
1. Open server and client on host machine.
2. Open multiple terminals (30ish) to ssh into host account
3. Make each machine their part of the regression via the client file
4. When each machine is done kill the terminal.
5. Server machine will be interacting with client machines via sockets to collect parameters to average out. 
made base server.c and client.c files and fixed all headers/structure.

### 2026-01-14 - get code ssh with execlp and setup make commands for client file
- made changes to how we execlp to access clients with the correct ip addresses.
- set up commands in makefile to allow client files to run a command:
  - clients will need to: fork, exec, exit, parent should wait and then
  - return dimensions from data.txt.

