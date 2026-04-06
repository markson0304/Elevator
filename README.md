# Elevator Simulator

A two-elevator simulator with remote control via TCP client/server.

## Features

- Two elevators moving at one floor per second
- Remote control via TCP socket (port 8080)
- Real-time status broadcast to all connected clients
- Multiple clients supported simultaneously (multi-threaded server)
- Unit tests with Google Test

## Files

| File | Description |
|------|-------------|
| `Elevator.h` | Elevator class definition |
| `Elevator.cpp` | Main program (local UI) |
| `server.cpp` | TCP server — controls elevators |
| `client.cpp` | TCP client — sends commands remotely |
| `test_elevator.cpp` | Unit tests |

## Build

**Server:**
```bash
g++ server.cpp -std=c++17 -pthread -o server
```

**Client:**
```bash
g++ client.cpp -std=c++17 -pthread -o client
```

**Unit tests:**
```bash
g++ test_elevator.cpp -std=c++17 \
  -I/opt/homebrew/Cellar/googletest/1.17.0/include \
  -L/opt/homebrew/Cellar/googletest/1.17.0/lib \
  -lgtest -lgtest_main -pthread -o test
```

## Usage

1. Start the server:
```bash
./server
```

2. Connect with a client (can open multiple terminals):
```bash
./client
```

3. Enter commands:

| Command | Description |
|---------|-------------|
| `move <id> <floor>` | Move elevator to target floor |
| `status <id>` | Query current floor of elevator |
| `quit` | Disconnect |

**Examples:**
```
move 1 5     → Move elevator 1 to floor 5
move 2 3     → Move elevator 2 to floor 3
status 1     → Query elevator 1's current floor
```

## Architecture

```
Client A ──┐
Client B ──┤── Server ── Elevator 1
Client C ──┘         └── Elevator 2
```

- Each client connection runs in its own thread
- Each elevator has its own mutex to allow simultaneous movement
- Server broadcasts status to all clients when elevator floors change

## Run Unit Tests

```bash
./test
```
