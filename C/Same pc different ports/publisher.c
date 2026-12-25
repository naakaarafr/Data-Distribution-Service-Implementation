#include <stdio.h>
#include <stdlib.h>
#include "ddsc/dds.h"
#include "TestData.h"

int main()
{
    dds_entity_t participant;
    dds_entity_t topic;
    dds_entity_t writer;

    Radar_Target data;

    participant = dds_create_participant(
        0, NULL, NULL
    );

    if (participant < 0)
        return 1;

    topic = dds_create_topic(
        participant,
        &Radar_Target_desc,
        "RadarTopic",
        NULL, NULL
    );

    if (topic < 0)
        return 1;

    writer = dds_create_writer(
        participant,
        topic,
        NULL, NULL
    );

    if (writer < 0)
        return 1;

    data.radar_id = 1;
    data.target_id = 101;
    data.distance = 25.5f;
    data.velocity = 120.0f;

    printf("Publishing radar data...\n");

    dds_write(writer, &data);

    printf("Data sent successfully!\n");

    dds_sleepfor(DDS_SECS(2));

    dds_delete(participant);

    return 0;
}