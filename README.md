[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/QfAIDTGi)
# Distributed Parallel Linear Regression

10F-ConningN-GereltodT

Naoki Conning, Turbold Gereltod

### Project Description:

Our project is a distributed parallel computing algorithm to solve a linear regression. Our code will have a data generator, which generates an n x m dimensional dataset with a pre-specified linear equation plus noise. When the server is run, it executes an ssh command with the executable file call which runs a client file. Those client files will perform handshakes with the server to receive the generated regression data, then fork threads to breakup the data yet again into smaller batches for each thread to compute a regression on. Once each thread is done, it will send its data back to the parent thread. The parent thread averages the weights locally, and sends the averaged equation to the Master server. The master server averages the weights it recieves from its worker clients and prints the global weights.

### Architecture Visual

```
┌─────────────────────────────────────────────────────────────────┐
│                        MASTER SERVER (marge)                     │
│  - Generates/loads dataset                                       │
│  - Distributes data to worker machines via TCP                   │
│  - Collects and averages final weights                           │
└─────────────────────────────────────────────────────────────────┘
                              │
                              │ SSH + TCP
                              ▼
┌──────────────┐                ┌──────────────┐     ┌──────────────┐
│   Worker 1   │               │   Worker 2   │     │   Worker N   │
│  (client.c)  │                 │  (client.c)  │     │  (client.c)  │
└──────────────┘                 └──────────────┘ ... └──────────────┘
       │                 │                 │
       ▼
(process.c)               ▼                 ▼
┌───────────┐                   ┌──────────────┐     ┌──────────────┐
│ Thread 1  │
└───────────┘                  │ Local Forks  │     │ Local Forks  │
│           │                   │ (process.c)  │     │ (process.c)  │
│           │                   │  6 threads   │     │  6 threads   │
└───────────┘                     └──────────────┘     └──────────────┘
```

### Instructions:
User must be on marge, or sshed onto marge to initiate the server. run "make data" to create the dataset. The preset dataset is 100000 points with 32 dimensions per point. You can change it by running "./generate <num_data_points> <num_dimensions>". Then run "make server" and "make client" to compile the server,client, and algorithm files. the user can then run the regression with ./server. Results of the fitted weights will be printed, which can be compared to the initial setup weights. 

### Resources/ References:
- https://www.jmlr.org/papers/volume14/zhang13b/zhang13b.pdf
- https://beej.us/guide/bgnet/html/
