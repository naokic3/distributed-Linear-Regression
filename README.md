[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/QfAIDTGi)
# Distributed Parallel Linear Regression

10F-ConningN-GereltodT

Naoki Conning, Turbold Gereltod

### Project Description:

Our project is a distributed parallel computing algorithm to solve a linear regression. The architecture is a two level parallelization, where a master server on marge distributes batches of a dataset to multiple worker machines across a network via sockets, and each client worker then parallelizes again by forking processes that operate on shared memory. Each worker performs a traditional Gradient Descent on their batches, then send their fitted functions to the parent thread, who locally averages the weights. The parent thread then sends the locally averaged weights back to the master server, which globally aggregates all results and prints the final regression weights. This project demonstrates understanding of networking, command execution, shared memory, forking, communication with pipes.

### Architecture Visual

```
┌─────────────────────────────────────────────────────────────────┐
│                        MASTER SERVER (marge)                    │
│  - loads dataset                                                │
│  - Distributes data to worker clients                           │
│  - Collects and averages final weights                          │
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
    │ Thread 1  │      │ Thread 1  │         │ Thread 1  │
    └───────────┘      └───────────┘         └───────────┘
          :                 :                     :
    ┌───────────┐      ┌───────────┐         ┌───────────┐
    │ Thread 6  │      │ Thread 6  │         │ Thread 6  │
    └───────────┘      └───────────┘         └───────────┘
```

### Instructions:
User must be on marge, or sshed onto marge to initiate the server. run "make data" to create the dataset. The preset dataset is 100000 points with 32 dimensions per point. You can change it by running "./generate <num_data_points> <num_dimensions>". Then run "make server" and "make client" to compile the server,client, and algorithm files. the user can then run the regression with ./server. Results of the fitted weights will be printed, which can be compared to the initial setup weights. 

***MUST BE ON MARGE***
1. run "make data && make server && make client"
2. (optional) ./generate <num_data_points> <num_dimensions> (custom dataset dimensions)
3. run "./server"
4. compare results!


### Resources/ References:
- https://www.jmlr.org/papers/volume14/zhang13b/zhang13b.pdf
- https://beej.us/guide/bgnet/html/

NOTE: Naoki worked on the wrong repo for ~2 days. DEVLOG and work for those days was copied over, but timeline history can be viewed in the repo: https://github.com/Stuycs-K/p03-finalproject-naokic2#
