# Sockets tutorial

Sockets tutorial is just a basic tutorial function on how to implement a socket client and server connection

## Installation

there's no way to install this without downloading the source files but since this is a tutorial I though it would be bad form not to have the general expected categories

Build with the following instructions
```bash
cmake -b build
cmake -build build
```

## Usage

you have to execute these two commands from two separate terminals
```bash
./build/server
```
and then once the server is running
```bash
./build/client
```

you'll know it works because both terminals will execute, and you'll see the "Hello, server!" message from the server terminal window.

## Contributing

Feel free to fork from this to start from your project. all credits go to geeksforgeeks for their page detailing how to implement this (although they had no error catching implemented but for basic stuff I guess that's overkill)

No tests have been implemented and if you want to make a pull request I'd be surprised but they are welcome.
