
from dataclasses import dataclass

from cyclonedds.domain import DomainParticipant
from cyclonedds.topic import Topic
from cyclonedds.sub import DataReader
from cyclonedds.idl import IdlStruct
from cyclonedds.util import duration


@dataclass
class RadarData(IdlStruct):
    object_id: int
    distance: float
    speed: float
    angle: float


participant = DomainParticipant()

topic = Topic(participant, "RadarData", RadarData)

reader = DataReader(participant, topic)

print("Radar Subscriber Started...")

try:
    while True:
        for data in reader.take_iter(timeout=duration(seconds=1)):
            print("\nNew Radar Detection Received")
            print("----------------------------")
            print("Object ID:", data.object_id)
            print("Distance:", data.distance, "km")
            print("Speed:", data.speed, "m/s")
            print("Angle:", data.angle, "degrees")

except KeyboardInterrupt:
    print("Subscriber stopped.")
