# Final Project Proposal

## Group Members:

Naoki Conning and Turbold Gereltod

# Intentions:

We are building a distributed parallel computing system to solve a Linear Regression.
1. A data generator will create synthetic data based on a pre-specified linear equation with added noise.
2. The server splits the training workload across multiple computers and threads will be used to computer weights piecewise based on the generated data. We will use Batch Gradient Descent and Model Averaging to attempt to reconstruct the original equation from the noisy data. 
3. The clients (run on lab machines) will return weights that will be averaged by the server.


# Intended usage:

1. Data Generation: The user runs the generator to create a dataset with a known linear equation + gaussian noise. The real function is printed.
2. Distributed training: The user initiates the master server, which SSH's into ~30 lab computers to execute the worker clients. Each worker recieves a batch of data, forks local processes, and then sends the averaged function back to the Master Server. This is split into phases to make use of distributed computing: Forking, Generated Data Transfer, Local Computation, and finally Computed Weight Transfer.
3. Printing results: The master server will then print the fitted linear funciton according to the average of the computed weights on the lab machines.

OUTPUT: Once all the workers complete their training and report back to the master server, the master calculates the global weights and prints them alongside the Mean Squared Error.


# Technical Details:

We will be using:
- Dynamic memory: Using malloc/calloc to process large matrices and weight vectors.
- Processes: Using fork for 8 parallel worker processes.
- Shared Memory (communication across processes)
- Sockets (networking across computers)
- Pipes (communication across processes)

# Intended pacing:

Will complete data generation and gradient descent algorithm by friday.
Will complete the local parallel part of the system by tuesday.
Will implement the network socket part of the system by friday.
