[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/QfAIDTGi)
# Distributed Parallel Linear Regression

10F-ConningN-GereltodT

Naoki Conning, Turbold Gereltod

Video Link: https://drive.google.com/file/d/1bfcbA19pPWhVRZyW-G9eS9Tw4Rm_2yOw/view?usp=drive_link

### Project Description:

Our project is a distributed parallel computing algorithm to solve a linear regression. The architecture is a two level parallelization, where a master server on marge distributes batches of a dataset to multiple worker machines across a network via sockets, and each client worker then parallelizes again by forking processes that operate on shared memory. Each worker performs a traditional Gradient Descent on their batches, then send their fitted functions to the parent thread, who locally averages the weights. The parent thread then sends the locally averaged weights back to the master server, which globally aggregates all results and prints the final regression weights. This project demonstrates understanding of networking, command execution, shared memory, forking, communication with pipes.

### Architecture Visual

```
┌─────────────────────────────────────────────────────────────────┐
│                        MASTER SERVER (marge)                    │
│  - loads dataset                                                │
│  - Distributes data to worker clients                           │               │
└─────────────────────────────────────────────────────────────────┘
                              │
                              │ SSH and TCP
                              ▼
                          (client.c)
   ┌──────────────┐   ┌──────────────┐     ┌──────────────┐
   │   Worker 1   │   │   Worker 2   │ ... │   Worker N   │
   └──────────────┘   └──────────────┘     └──────────────┘
          │                  │                     │
          ▼                  ▼                     ▼
     (process.c)        (process.c)           (process.c)   
    ┌───────────┐      ┌───────────┐         ┌───────────┐
    │Processes 1│      │Processes 1│         │Processes 1│
    └───────────┘      └───────────┘         └───────────┘
          :                 :                     :
    ┌───────────┐      ┌───────────┐         ┌───────────┐
    │Processes 6│      │Processes 6│         │Processes 6│
    └───────────┘      └───────────┘         └───────────┘
                              │ 
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                        MASTER SERVER (marge)                    │
│  - Receives back all the finished weights                       │
│  - Collects and averages final weights                          │
└─────────────────────────────────────────────────────────────────┘

```

### Instructions:
User must be on marge, or sshed onto marge to initiate the server. The preset dataset generation condition is 100000 points with 32 dimensions per point. You can change it by editing simple numerical variables in the makefile. Run "make all" to compile files needed and run the distributed computing. Compare results!


### Resources/ References:
- https://www.jmlr.org/papers/volume14/zhang13b/zhang13b.pdf
- https://beej.us/guide/bgnet/html/

NOTE: 
- Naoki worked on the wrong repo for ~2 days. DEVLOG and work for those days was copied over, but timeline history can be viewed in the repo: https://github.com/Stuycs-K/p03-finalproject-naokic2#
- Turo was late to the project due to being in Mongolia over Winter Break.

