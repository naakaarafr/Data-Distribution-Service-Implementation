#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dds/dds.h>
#include "RadarData.h"

#define MAX_SAMPLES 16

int main(void)
{
    dds_entity_t participant = dds_create_participant(0, NULL, NULL);
    if (participant < 0) {
        fprintf(stderr, "DDS participant creation failed: %s\n",
                dds_strretcode(participant));
        return 1;
    }

    dds_entity_t topic = dds_create_topic(
        participant, &RadarData_desc, "RadarTopic", NULL, NULL);
    if (topic < 0) {
        fprintf(stderr, "DDS topic creation failed: %s\n",
                dds_strretcode(topic));
        dds_delete(participant);
        return 1;
    }

    dds_entity_t subscriber = dds_create_subscriber(participant, NULL, NULL);
    if (subscriber < 0) {
        fprintf(stderr, "DDS subscriber creation failed.\n");
        dds_delete(participant);
        return 1;
    }

    dds_qos_t *qos = dds_create_qos();
    dds_qset_reliability(qos, DDS_RELIABILITY_RELIABLE, DDS_SECS(5));
    dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 32);

    dds_entity_t reader = dds_create_reader(subscriber, topic, qos, NULL);
    dds_delete_qos(qos);

    if (reader < 0) {
        fprintf(stderr, "DDS reader creation failed: %s\n",
                dds_strretcode(reader));
        dds_delete(participant);
        return 1;
    }

    void *samples[MAX_SAMPLES] = {0};
    dds_sample_info_t infos[MAX_SAMPLES];

    printf("DDS receiver running. Waiting on RadarTopic...\n");

    for (;;) {
        dds_return_t count = dds_take(reader, samples, infos,
                                      MAX_SAMPLES, MAX_SAMPLES);
        if (count < 0) {
            fprintf(stderr, "DDS take failed: %s\n", dds_strretcode(count));
            usleep(100000);
            continue;
        }

        for (dds_return_t i = 0; i < count; i++) {
            if (infos[i].valid_data) {
                const struct RadarData *data =
                    (const struct RadarData *)samples[i];

                printf("\n--- Radar data received via DDS ---\n");
                printf("Radar ID : %lu\n", data->radar_id);
                printf("Latitude : %.4f\n", data->latitude);
                printf("Longitude: %.4f\n", data->longitude);
                printf("Altitude : %.2f\n", data->altitude);
                printf("Speed    : %lu\n", data->speed);
                fflush(stdout);
            }
        }

        if (count > 0)
            dds_return_loan(reader, samples, count);

        usleep(10000);
    }

    dds_delete(participant);
    return 0;
}
