
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dds/dds.h>
#include "RadarData.h"

int main()
{
    dds_entity_t participant;
    dds_entity_t topic;
    dds_entity_t publisher;
    dds_entity_t writer;

    struct RadarData data;

    participant = dds_create_participant(0, NULL, NULL);

    if (participant < 0) {
        printf("Participant creation failed: %s\n",
               dds_strretcode(participant));
        return 1;
    }

    topic = dds_create_topic(
        participant,
        &RadarData_desc,
        "RadarTopic",
        NULL,
        NULL
    );

    if (topic < 0) {
        printf("Topic creation failed\n");
        dds_delete(participant);
        return 1;
    }

    publisher = dds_create_publisher(
        participant,
        NULL,
        NULL
    );

    if (publisher < 0) {
        printf("Publisher creation failed\n");
        dds_delete(participant);
        return 1;
    }

    writer = dds_create_writer(
        publisher,
        topic,
        NULL,
        NULL
    );

    if (writer < 0) {
        printf("Writer creation failed\n");
        dds_delete(participant);
        return 1;
    }

    data.radar_id = 101;
    data.latitude = 28.6139f;
    data.longitude = 77.2090f;
    data.altitude = 1500.5f;
    data.speed = 450;

    printf("DDS Publisher Started\n");

    while (1)
    {
        dds_return_t status = dds_write(writer, &data);

        if (status >= 0) {
            printf("\nRadar Data Sent Successfully\n");
            printf("Radar ID: %lu\n", data.radar_id);
            printf("Latitude: %f\n", data.latitude);
            printf("Longitude: %f\n", data.longitude);
            printf("Altitude: %f\n", data.altitude);
            printf("Speed: %lu\n", data.speed);
        }
        else {
            printf("DDS Write Failed: %s\n",
                   dds_strretcode(status));
        }

        sleep(2);
    }

    dds_delete(participant);

    return 0;
}
