#include <stdio.h>
#include <stdlib.h>
#include "ddsc/dds.h"
#include "TestData.h"

int main()
{
    dds_entity_t participant;
    dds_entity_t topic;
    dds_entity_t reader;

    Radar_Target *data;
    void *samples[1];
    dds_sample_info_t info[1];

    dds_return_t ret;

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

    reader = dds_create_reader(
        participant,
        topic,
        NULL, NULL
    );

    if (reader < 0)
        return 1;

    printf("Waiting for radar data...\n");

    samples[0] = Radar_Target_alloc();

    while (1)
    {
        ret = dds_take(
            reader,
            samples,
            info,
            1,
            1
        );

        if (ret < 0)
            break;

        if (ret > 0 && info[0].valid_data)
        {
            data = (Radar_Target *)samples[0];

            printf("\nRadar Data Received!\n");
            printf("Radar ID: %d\n", data->radar_id);
            printf("Target ID: %d\n", data->target_id);
            printf("Distance: %.2f\n", data->distance);
            printf("Velocity: %.2f\n", data->velocity);

            break;
        }

        dds_sleepfor(DDS_MSECS(20));
    }

    Radar_Target_free(samples[0], DDS_FREE_ALL);

    dds_delete(participant);

    return 0;
}