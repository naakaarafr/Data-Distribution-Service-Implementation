# DDS Two-Way Chat (C + Eclipse Cyclone DDS)

A simple terminal chat between two computers using Eclipse Cyclone DDS.

Each computer runs `chat.c`, which creates both a DDS `DataWriter` and a `DataReader` on the `ChatTopic` topic. The two programs can therefore send and receive messages simultaneously.

## Repository layout

- `Computer_A/` — configure its XML with Computer B's IP; run with ID `1`.
- `Computer_B/` — configure its XML with Computer A's IP; run with ID `2`.

Both folders contain the same `ChatMessage.idl` and `chat.c`. The XML peer address is the *other computer's* IP.

## Requirements

- Linux (the sample uses POSIX threads and terminal input)
- Eclipse Cyclone DDS, including `libddsc` development headers
- Cyclone DDS IDL compiler (`idlc`)
- GCC

## Build and run

On each computer, enter its respective folder and follow that folder's README.

Computer A:
```bash
cd Computer_A
idlc -l c ChatMessage.idl
gcc chat.c ChatMessage.c -o chat -lddsc -pthread
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./chat 1
```

Computer B:
```bash
cd Computer_B
idlc -l c ChatMessage.idl
gcc chat.c ChatMessage.c -o chat -lddsc -pthread
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./chat 2
```

## Network notes

- Both machines must be able to route UDP traffic to each other.
- Permit Cyclone DDS discovery and data traffic through host/network firewalls.
- `AllowMulticast=false` uses unicast peer discovery. The peer address alone does not create network connectivity or bypass NAT/firewall restrictions.
- Both applications use Domain ID `0` and topic `ChatTopic`.
- The example uses RELIABLE QoS and a keep-last history of 32 samples.
- Messages are limited to 255 characters by the bounded IDL string.

## Usage

Type a message and press Enter. Type `/quit` to exit.

Each side ignores messages with its own `sender_id`, so the sender does not echo its own messages in the terminal.
