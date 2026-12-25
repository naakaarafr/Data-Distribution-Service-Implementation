
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dds/dds.h>
#include "RadarData.h"

#define MAX_SAMPLES 10

int main()
{
    dds_entity_t participant;
    dds_entity_t topic;
    dds_entity_t subscriber;
    dds_entity_t reader;

    dds_sample_info_t info[MAX_SAMPLES];
    void *samples[MAX_SAMPLES] = {0};

    participant = dds_create_participant(0, NULL, NULL);

    if (participant < 0) {
        printf("Participant creation failed\n");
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

    subscriber = dds_create_subscriber(
        participant,
        NULL,
        NULL
    );

    if (subscriber < 0) {
        printf("Subscriber creation failed\n");
        dds_delete(participant);
        return 1;
    }

    reader = dds_create_reader(
        subscriber,
        topic,
        NULL,
        NULL
    );

    if (reader < 0) {
        printf("Reader creation failed\n");
        dds_delete(participant);
        return 1;
    }

    printf("DDS Subscriber Started\n");
    printf("Waiting for Radar Data...\n");

    while (1)
    {
        dds_return_t count = dds_take(
            reader,
            samples,
            info,
            MAX_SAMPLES,
            MAX_SAMPLES
        );

        if (count < 0) {
            printf("DDS Receive Error: %s\n",
                   dds_strretcode(count));
            sleep(1);
            continue;
        }

        for (int i = 0; i < count; i++)
        {
            if (info[i].valid_data)
            {
                struct RadarData *received =
                    (struct RadarData *)samples[i];

                printf("\n========== RADAR DATA ==========\n");

                printf("Radar ID : %lu\n",
                       received->radar_id);

                printf("Latitude : %.4f\n",
                       received->latitude);

                printf("Longitude: %.4f\n",
                       received->longitude);

                printf("Altitude : %.2f\n",
                       received->altitude);

                printf("Speed    : %lu\n",
                       received->speed);

                printf("================================\n");
            }
        }

        if (count > 0) {
            dds_return_loan(reader, samples, count);
        }

        usleep(10000);
    }

    dds_delete(participant);

    return 0;
}
