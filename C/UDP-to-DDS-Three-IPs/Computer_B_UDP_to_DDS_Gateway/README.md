# Computer B — UDP-to-DDS Gateway

Receives UDP datagrams on port 5000, parses the radar fields, and publishes a typed `RadarData` sample to DDS topic `RadarTopic`.

## Configure
Edit `cyclonedds.xml`; replace `DDS_RECEIVER_IP` with Computer C's reachable IP.

## Build
```bash
idlc -l c RadarData.idl
gcc udp_to_dds_gateway.c RadarData.c -o udp_to_dds_gateway -lddsc
```

## Run
```bash
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./udp_to_dds_gateway
```

The UDP socket binds to `0.0.0.0:5000`, so it listens on all IPv4 interfaces.
