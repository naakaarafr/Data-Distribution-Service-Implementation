
from dataclasses import dataclass
import time
import random

from cyclonedds.domain import DomainParticipant
from cyclonedds.topic import Topic
from cyclonedds.pub import DataWriter
from cyclonedds.idl import IdlStruct


@dataclass
class RadarData(IdlStruct):
    object_id: int
    distance: float
    speed: float
    angle: float


participant = DomainParticipant()

topic = Topic(participant, "RadarData", RadarData)

writer = DataWriter(participant, topic)

object_id = 1

print("Radar Publisher Started...")

try:
    while True:
        data = RadarData(
            object_id=object_id,
            distance=round(random.uniform(1, 100), 2),
            speed=round(random.uniform(10, 500), 2),
            angle=round(random.uniform(0, 360), 2)
        )

        writer.write(data)

        print("Published:", data)

        object_id += 1
        time.sleep(1)

except KeyboardInterrupt:
    print("Publisher stopped.")
