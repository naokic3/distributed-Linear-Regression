[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/QfAIDTGi)
# Distributed Parallel Regression

10F-ConningN-GereltodT

Naoki Conning, Turbold Gereltod

### Project Description:

Our project is a distributed parallel computing algorithm to solve a linear regression. Our code will have a data generator, which generates an n x m dimensional dataset with a pre-specified linear equation plus noise. When the server is run, it executes an ssh command with the executable file call which runs a client file. Those client files will perform handshakes with the server to receive the generated regression data, perform a regression, and send back the average weights for the amount of dimensions given by the regression data. 

### Instructions:
How does the user install/compile/run the program?
A student with a marge account can download our repo, remote ssh into their marge account (so their machine number is 0), run "make server", then "./server {points} {dimensions}".

How does the user interact with this program?
The user gets to pick how many points and dimensions there are for the regression analysis. When all is done, they will see the initial formula that generated the data and the best fit regression equation from the average of weights given by each client.
### Resources/ References:
- https://www.jmlr.org/papers/volume14/zhang13b/zhang13b.pdf
