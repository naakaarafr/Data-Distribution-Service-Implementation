# UDP-to-DDS Bridge Across Three Computers

A C implementation demonstrating a UDP-to-DDS gateway across three different IP addresses using Eclipse Cyclone DDS.

## Architecture

```text
Computer A                 Computer B                         Computer C
UDP Sender  -- UDP:5000 --> UDP-to-DDS Gateway -- DDS Topic --> DDS Receiver
                            (RadarTopic)
```

- **Computer A:** Sends a UDP datagram to Computer B.
- **Computer B:** Receives UDP, validates/parses the payload, creates a `RadarData` sample, and publishes it through DDS.
- **Computer C:** Subscribes to `RadarTopic` and prints the received structure.

## Repository layout

- `Computer_A_UDP_Sender/` — UDP sender; no DDS installation needed.
- `Computer_B_UDP_to_DDS_Gateway/` — UDP receiver + DDS publisher + Cyclone DDS XML.
- `Computer_C_DDS_Receiver/` — DDS subscriber + Cyclone DDS XML.

The `RadarData.idl` file is identical on Computers B and C.

## Network configuration

Use your actual reachable addresses:

| Computer | Example IP | Role |
|---|---|---|
| A | `192.168.1.10` | UDP sender |
| B | `192.168.1.20` | UDP-to-DDS gateway |
| C | `192.168.1.30` | DDS receiver |

1. Run the UDP sender with Computer B's IP as its argument.
2. In Computer B's `cyclonedds.xml`, set `DDS_RECEIVER_IP` to Computer C's IP.
3. In Computer C's `cyclonedds.xml`, set `GATEWAY_IP` to Computer B's IP.

The example IPs are placeholders; replace them with the addresses on your network.

## Build and run

### Computer A
```bash
cd Computer_A_UDP_Sender
gcc udp_sender.c -o udp_sender
./udp_sender GATEWAY_IP
```

### Computer B
Install Eclipse Cyclone DDS development headers/library and `idlc`, then:
```bash
cd Computer_B_UDP_to_DDS_Gateway
idlc -l c RadarData.idl
gcc udp_to_dds_gateway.c RadarData.c -o udp_to_dds_gateway -lddsc
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./udp_to_dds_gateway
```

### Computer C
Install Eclipse Cyclone DDS development headers/library and `idlc`, then:
```bash
cd Computer_C_DDS_Receiver
idlc -l c RadarData.idl
gcc dds_receiver.c RadarData.c -o dds_receiver -lddsc
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./dds_receiver
```

Start Computer C's receiver, then Computer B's gateway, then Computer A's sender.

## UDP message format

Computer A sends one text datagram per line:
```text
radar_id,latitude,longitude,altitude,speed
```

Example:
```text
101,28.6139,77.2090,1500.5,450
```

Computer B parses the fields and publishes them as the IDL-defined DDS structure. This avoids sending a raw C struct over UDP, which can be sensitive to padding, byte order, and ABI differences.

## Network/firewall notes

- Computer A must be able to send UDP to Computer B on port `5000`.
- Computer B and Computer C must have IP routing between them.
- Allow UDP port `5000` on Computer B's firewall.
- Allow the Cyclone DDS discovery and data UDP traffic between Computers B and C. With multicast disabled, the configured peer IPs enable unicast discovery, but do not bypass firewalls, NAT, or missing routes.
- Both DDS applications use Domain ID `0`, topic `RadarTopic`, and RELIABLE QoS.
- This sample is a learning/demo bridge, not a safety-certified or hardened radar transport system.
