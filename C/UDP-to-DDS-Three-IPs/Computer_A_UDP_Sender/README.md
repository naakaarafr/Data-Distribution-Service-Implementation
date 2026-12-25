# Computer A — UDP Sender

Sends a CSV-like UDP datagram to Computer B's gateway on UDP port 5000.

## Build
```bash
gcc udp_sender.c -o udp_sender
```

## Run
```bash
./udp_sender GATEWAY_IP
```

Enter each message as:
```text
radar_id,latitude,longitude,altitude,speed
```

Example:
```text
101,28.6139,77.2090,1500.5,450
```
Type `/quit` to exit.
