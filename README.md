# DDS (Data Distribution Service) Examples

A collection of **Eclipse Cyclone DDS** examples in **C** and **Python**, demonstrating publish/subscribe messaging, cross-machine unicast discovery, bidirectional communication, and protocol bridging (UDP-to-DDS).

---

## Repository Structure

```text
DDS/
├── Python/
│   ├── sender.py                        # Python RadarData publisher
│   └── reciever.py                      # Python RadarData subscriber
└── C/
    ├── Same pc different ports/         # Local CMake pub/sub (Radar::Target)
    │   ├── CMakeLists.txt
    │   ├── TestData.idl
    │   ├── publisher.c
    │   └── subscriber.c
    ├── Different IPs/                   # Two-machine unicast pub/sub (RadarData)
    │   ├── System1/                     # Sender (sender.c, RadarData.idl, cyclonedds.xml)
    │   └── System2/                     # Receiver (receiver.c, RadarData.idl, cyclonedds.xml)
    ├── DDS-Two-Way-Chat/                # Bidirectional terminal chat over DDS
    │   ├── Computer_A/                  # Chat node A (ID 1)
    │   ├── Computer_B/                  # Chat node B (ID 2)
    │   └── README.md
    └── UDP-to-DDS-Three-IPs/            # 3-machine UDP-to-DDS gateway bridge
        ├── Computer_A_UDP_Sender/       # Plain UDP sender (no DDS required)
        ├── Computer_B_UDP_to_DDS_Gateway/ # UDP receiver + DDS publisher
        ├── Computer_C_DDS_Receiver/     # DDS subscriber
        └── README.md
```

---

## Prerequisites

### For Python Examples
- Python 3.8+
- `cyclonedds` Python package:
  ```bash
  pip install cyclonedds
  ```

### For C Examples
- **Eclipse Cyclone DDS** (including `libddsc` development headers and the `idlc` IDL compiler)
- **GCC** (or compatible C compiler)
- **CMake** (>= 3.16, required for `C/Same pc different ports/`)
- **Linux / POSIX** environment (required for `C/DDS-Two-Way-Chat/`, which uses `pthread` and POSIX terminal input)

---

## Projects

### 1. Python — RadarData Pub/Sub (`Python/`)

A minimal Python publish/subscribe example using `cyclonedds` and `@dataclass` IDL structs.

- **Topic:** `RadarData`
- **Data Type (`RadarData`):** `object_id` (int), `distance` (float), `speed` (float), `angle` (float)
- **Run:**
  ```bash
  # Terminal 1 (Subscriber)
  python Python/reciever.py

  # Terminal 2 (Publisher)
  python Python/sender.py
  ```

---

### 2. C — Same PC, Different Ports (`C/Same pc different ports/`)

A CMake-based local publish/subscribe example simulating radar target detections on a single machine.

- **IDL Type (`TestData.idl`):** `Radar::Target` (`radar_id`, `target_id`, `distance`, `velocity`)
- **Build & Run:**
  ```bash
  cd "C/Same pc different ports"
  mkdir build && cd build
  cmake ..
  cmake --build .
  ```
  Run `./subscriber` and `./publisher` in separate terminals.

---

### 3. C — Different IPs (`C/Different IPs/`)

A two-machine C publish/subscribe example using `cyclonedds.xml` for unicast peer discovery across different IP addresses.

- **IDL Type (`RadarData.idl`):** `RadarData` (`radar_id`, `latitude`, `longitude`, `altitude`, `speed`)
- **Setup:**
  1. Update `System1/cyclonedds.xml` with System 2's IP address, and `System2/cyclonedds.xml` with System 1's IP address.
  2. Compile on each system using `idlc` and `gcc`:
     ```bash
     # System 1 (Sender)
     cd "C/Different IPs/System1"
     idlc -l c RadarData.idl
     gcc sender.c RadarData.c -o sender -lddsc
     export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
     ./sender

     # System 2 (Receiver)
     cd "C/Different IPs/System2"
     idlc -l c RadarData.idl
     gcc receiver.c RadarData.c -o receiver -lddsc
     export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
     ./receiver
     ```

---

### 4. C — DDS Two-Way Chat (`C/DDS-Two-Way-Chat/`)

A bidirectional terminal chat application between two computers. Each node creates both a `DataWriter` and a `DataReader` on `ChatTopic` (Domain ID `0`, `RELIABLE` QoS, keep-last history of `32`), ignoring messages matching its own `sender_id`.

- **IDL Type (`ChatMessage.idl`):** Bounded string message (up to 255 characters) with `sender_id`
- **Build & Run:**
  ```bash
  # Computer A (ID 1)
  cd C/DDS-Two-Way-Chat/Computer_A
  idlc -l c ChatMessage.idl
  gcc chat.c ChatMessage.c -o chat -lddsc -pthread
  export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
  ./chat 1

  # Computer B (ID 2)
  cd C/DDS-Two-Way-Chat/Computer_B
  idlc -l c ChatMessage.idl
  gcc chat.c ChatMessage.c -o chat -lddsc -pthread
  export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
  ./chat 2
  ```
- Type a message and press Enter to send; type `/quit` to exit. See [C/DDS-Two-Way-Chat/README.md](C/DDS-Two-Way-Chat/README.md) for full details.

---

### 5. C — UDP-to-DDS Three-IPs Bridge (`C/UDP-to-DDS-Three-IPs/`)

A three-machine gateway architecture that bridges raw UDP datagrams into a DDS domain:

```text
Computer A                 Computer B                         Computer C
UDP Sender  -- UDP:5000 --> UDP-to-DDS Gateway -- DDS Topic --> DDS Receiver
                            (RadarTopic)
```

- **Computer A (`Computer_A_UDP_Sender/`):** Sends comma-separated `radar_id,latitude,longitude,altitude,speed` text datagrams to Computer B on UDP port `5000` (no DDS installation required).
- **Computer B (`Computer_B_UDP_to_DDS_Gateway/`):** Receives UDP datagrams, parses them into `RadarData`, and publishes them on `RadarTopic`.
- **Computer C (`Computer_C_DDS_Receiver/`):** Subscribes to `RadarTopic` and prints received samples.
- See [C/UDP-to-DDS-Three-IPs/README.md](C/UDP-to-DDS-Three-IPs/README.md) for IP configuration, build commands, and firewall notes.

---

## Networking Notes

- **Unicast vs. Multicast:** Multi-machine examples use `cyclonedds.xml` with `AllowMulticast=false` and explicit `<Peers>` IP addresses. Ensure `CYCLONEDDS_URI` points to the local `cyclonedds.xml` before running.
- **Firewalls:** Allow UDP traffic for Cyclone DDS discovery and data ports between participating hosts (and UDP port `5000` for the UDP-to-DDS gateway).
