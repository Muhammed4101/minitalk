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

### Bonus

- **Message acknowledgement:** after the final `'\0'` the server answers with
  `SIGUSR2` instead of `SIGUSR1`; the client then prints
  `Message received by the server (N bytes).`
- **Unicode support:** the bonus server buffers the bytes of each UTF-8
  character (1 to 4 bytes, detected from the leading byte) and writes the
  whole character at once. Invalid bytes are printed as they are, so they never
  block the output.

## Instructions

Compile:

```sh
make          # builds ./server and ./client
make bonus    # builds ./server_bonus and ./client_bonus
make clean    # removes object files
make fclean   # removes object files and executables
make re       # rebuilds everything
```

Run (in two terminals):

```sh
./server
# Server PID: 4242

./client 4242 "Hello, 42!"
```

Bonus:

```sh
./server_bonus
./client_bonus 4242 "Merhaba dünya 🚀 日本語"
# Message received by the server (29 bytes).
```

The client returns `1` and prints an error for a wrong number of arguments,
an invalid or non-existent PID, or a server that stops responding.

## Resources

- `man 2 sigaction`, `man 2 kill`, `man 7 signal`, `man 3 usleep`
- [The GNU C Library – Signal Handling](https://www.gnu.org/software/libc/manual/html_node/Signal-Handling.html)
- [Linux man page: signal(7) – standard signals are not queued](https://man7.org/linux/man-pages/man7/signal.7.html)
- [UTF-8 – RFC 3629](https://www.rfc-editor.org/rfc/rfc3629)
- [42 Norm / norminette](https://github.com/42School/norminette)

### AI usage

An AI assistant (Claude) was used to produce a first version of the code, the
Makefile and this README, and to write test scripts (speed, Unicode, several
clients, invalid PIDs, a client killed mid-message). All the code was then
reviewed, tested and checked with `norminette`.
