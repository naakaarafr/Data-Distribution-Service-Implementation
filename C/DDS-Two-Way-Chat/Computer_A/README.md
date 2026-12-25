# Computer A — DDS Chat

This program is both a DDS publisher and subscriber. It can send and receive chat messages.

## Configure
Edit `cyclonedds.xml` and replace `RECEIVER_IP` with Computer B's reachable IP address.

## Build (Ubuntu/Debian)
Install Eclipse Cyclone DDS development files and the IDL compiler first.

```bash
idlc -l c ChatMessage.idl
gcc chat.c ChatMessage.c -o chat -lddsc -pthread
```

## Run
```bash
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./chat 1
```

Type a message and press Enter. Type `/quit` to exit.
