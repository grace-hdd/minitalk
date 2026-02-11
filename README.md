# Minitalk

A simple client-server communication program using UNIX signals. This project demonstrates inter-process communication (IPC) in C by sending messages between two processes using only `SIGUSR1` and `SIGUSR2` signals.

## 📑 Table of Contents

- [About](#about)
- [Features](#features)
- [How It Works](#how-it-works)
- [Prerequisites](#prerequisites)
- [Installation](#installation)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Technical Details](#technical-details)
- [Examples](#examples)
- [Building and Cleaning](#building-and-cleaning)
- [Author](#author)

## 📖 About

Minitalk is a 42 school project that implements a client-server communication system using UNIX signals. The server displays its Process ID (PID) and waits to receive messages from the client. The client takes the server's PID and a string as parameters, then sends the string to the server by encoding each character as a sequence of bits transmitted via signals.

## ✨ Features

- **Efficient Communication**: Uses only two UNIX signals (`SIGUSR1` and `SIGUSR2`) for data transmission
- **Bit-by-Bit Transmission**: Each character is sent bit by bit for reliable communication
- **Signal Handling**: Implements robust signal handling using `sigaction`
- **Custom Printf**: Uses a custom implementation of printf (ft_printf)
- **Error Handling**: Validates inputs and handles edge cases
- **Lightweight**: Minimal dependencies, pure C implementation

## 🔧 How It Works

The communication protocol works as follows:

1. **Server Initialization**: The server starts and displays its PID
2. **Signal Registration**: The server registers handlers for `SIGUSR1` and `SIGUSR2`
3. **Client Connection**: The client takes the server's PID and a message as arguments
4. **Bit Transmission**: 
   - Each character is converted to 8 bits
   - `SIGUSR1` represents a `0` bit
   - `SIGUSR2` represents a `1` bit
   - Bits are sent from most significant to least significant
5. **Message Reconstruction**: The server receives signals and reconstructs the message bit by bit
6. **Display**: The server displays the complete message once received

## 📋 Prerequisites

- GCC compiler
- Make
- Unix-like operating system (Linux, macOS, etc.)
- Standard C library

## 🚀 Installation

1. Clone the repository:
```bash
git clone https://github.com/grace-hdd/minitalk.git
cd minitalk
```

2. Build the project:
```bash
make
```

This will compile both the server and client executables.

## 💻 Usage

### Starting the Server

1. Open a terminal and run the server:
```bash
./server
```

2. The server will display its PID (Process ID):
```
12345
```
Keep this terminal open and note the PID.

### Sending Messages from Client

1. Open a new terminal in the same directory
2. Run the client with the server's PID and your message:
```bash
./client <SERVER_PID> "Your message here"
```

Example:
```bash
./client 12345 "Hello, World!"
```

3. The message will appear in the server's terminal
4. The client will confirm: `Message sent successfully`

## 📁 Project Structure

```
minitalk/
├── Makefile           # Build configuration
├── client.c           # Client source code
├── server.c           # Server source code
├── ft_printf/         # Custom printf implementation
│   ├── ft_printf.c
│   ├── ft_printf.h
│   ├── handlers.c
│   ├── handlers2.c
│   ├── utils.c
│   └── libft/         # Custom C library
└── README.md          # This file
```

## 🔬 Technical Details

### Signal Communication

- **SIGUSR1**: Represents a binary `0`
- **SIGUSR2**: Represents a binary `1`
- **Timing**: 100 microseconds delay between signals to ensure reliable transmission
- **Encoding**: 8-bit ASCII character encoding
- **Termination**: Null character (`\0`) signals end of message

### Server Implementation

```c
// Signal handler reconstructs characters bit by bit
void handler(int signum)
{
    static int current_char;
    static int bit_index;
    
    current_char <<= 1;           // Shift left to make room for next bit
    if (signum == SIGUSR2)
        current_char |= 1;        // Set bit to 1 if SIGUSR2
    bit_index++;
    
    if (bit_index == 8)           // Full byte received
    {
        write(1, &current_char, 1); // Display character
        current_char = 0;
        bit_index = 0;
    }
}
```

### Client Implementation

```c
// Sends each character as 8 bits using signals
void send_char_as_bit(pid_t server_pid, char character)
{
    int bit_index = 7;
    
    while (bit_index >= 0)
    {
        if ((character >> bit_index) & 1)
            kill(server_pid, SIGUSR2);  // Send 1
        else
            kill(server_pid, SIGUSR1);  // Send 0
        usleep(100);                     // Wait between signals
        bit_index--;
    }
}
```

## 📝 Examples

### Example 1: Simple Message
```bash
# Terminal 1
./server
# Output: 1234

# Terminal 2
./client 1234 "Hi"
# Output: Message sent successfully

# Terminal 1 shows: Hi
```

### Example 2: Long Message
```bash
./client 1234 "The quick brown fox jumps over the lazy dog"
```

### Example 3: Special Characters
```bash
./client 1234 "Hello! 123 @#$%"
```

### Example 4: Unicode/Emoji (ASCII only by default)
```bash
./client 1234 "Have a nice day!"
```

## 🛠️ Building and Cleaning

### Compile the project:
```bash
make
```

### Clean object files:
```bash
make clean
```

### Clean everything (object files and executables):
```bash
make fclean
```

### Recompile from scratch:
```bash
make re
```

## 📚 Additional Notes

- The server can handle multiple messages sequentially
- Each message must be sent from a separate client instance
- Messages are displayed in real-time as they are received
- The server runs indefinitely until manually terminated (Ctrl+C)
- For very long messages, consider the signal queue limitations of your system

## ⚠️ Error Handling

The program handles the following error cases:

- **Invalid PID**: Client validates server PID before sending
- **Wrong number of arguments**: Usage message is displayed
- **Signal delivery**: 100μs delay ensures signal processing

## 🔒 Limitations

- Only supports ASCII characters (8-bit encoding)
- One-way communication (client to server only)
- No acknowledgment system implemented
- Sequential message handling
- System signal queue size may limit very large messages

## 🎓 Learning Outcomes

This project teaches:
- UNIX signal handling and IPC
- Bit manipulation and binary encoding
- Process communication in C
- Signal-based protocols
- Race condition awareness
- Real-time system programming

## 👤 Author

**Grace Haddad** (grhaddad)
- GitHub: [@grace-hdd](https://github.com/grace-hdd)

## 📄 License

This project is part of the 42 school curriculum.

## 🙏 Acknowledgments

- 42 Network for the project subject
- The open-source community for inspiration

---

**Note**: This project was created as part of the 42 school curriculum and demonstrates fundamental concepts in systems programming and inter-process communication.
