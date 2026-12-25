# Computer C — DDS Receiver

Subscribes to DDS topic `RadarTopic` and prints the structured radar data published by Computer B.

## Configure
Edit `cyclonedds.xml`; replace `GATEWAY_IP` with Computer B's reachable IP.

## Build
```bash
idlc -l c RadarData.idl
gcc dds_receiver.c RadarData.c -o dds_receiver -lddsc
```

## Run
```bash
export CYCLONEDDS_URI=file://$PWD/cyclonedds.xml
./dds_receiver
```
