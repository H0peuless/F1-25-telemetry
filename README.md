# F1 25 Telemetry

### Hopeuless

This project aims to retrieve information from the game F1 25, based on the UDP packets sent by the game.

Read ***Data Output from F1 25 v3.pdf*** for more details about the information sent by the game itself.

---

## Architecture

```
main
|
|----CMakeLists.txt
|
|----env.hpp
|
|----F1_25.hpp
|
|----telemetry-reception.cpp
```

`telemetry-reception.cpp` is the main program (for now). It retrieves all the information sent by the server (the server address is set in the `env.hpp` file) and parses it using `F1_25.hpp`, which contains all the data structures required to read the data coming from the game.

### Upcoming

- The next step will be to implement a UI to visualize the live data coming from the game on a remote computer.
- A further step could be the implementation of electronic actuators controlled by a Raspberry Pi or an ESP32, in a dedicated branch.

---

## Setup

To use the program, change the IP address contained in `env.hpp` as follows:

```cpp
#define SERVER "xxx.xxx.xxx.xxx" // Insert your server IP address
```

After that, you can compile the program directly.