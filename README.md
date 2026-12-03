*This project has been created as part of the 42 curriculum by muharsla.*

# minitalk

## Description

minitalk is a small client/server data exchange program that communicates
**only through UNIX signals** (`SIGUSR1` and `SIGUSR2`).

- `server` starts first and prints its PID, then waits for messages.
- `client` takes the server PID and a string, and sends the string to the
  server bit by bit. The server prints each message as soon as it arrives.
- The server can receive messages from many clients in a row without being
  restarted.

### Protocol

Each byte is sent as 8 signals, most significant bit first:
`SIGUSR1` = `0`, `SIGUSR2` = `1`. The end of a message is a `'\0'` byte.

Linux does not queue standard signals: if two identical signals are pending,
only one is delivered. To never lose a bit, the server **acknowledges every
bit** by sending `SIGUSR1` back to the client (it finds the client PID with
`sigaction` + `SA_SIGINFO` / `si_pid`). The client only sends the next bit
after receiving this acknowledgement. This makes the transfer reliable and
fast (about 20–30 ms for 100 characters), with no fixed sleeps.

If the server does not answer for about 5 seconds, the client stops with an
error instead of hanging forever.

### Several clients

The server serves one client at a time. If another client sends signals while
a message is in progress, those signals are ignored (the first message is not
corrupted) and that client exits with an error. If the current client dies in
the middle of a message, the next client takes over automatically.

### Global variables

- `client`: one global, `static volatile sig_atomic_t g_ack`. The signal
  handler sets it when an acknowledgement arrives; it is the only way for the
  handler to tell the sending loop that it may continue.
- `server`: no global variable. The receiving state lives in a `static`
  structure inside the signal handler.

