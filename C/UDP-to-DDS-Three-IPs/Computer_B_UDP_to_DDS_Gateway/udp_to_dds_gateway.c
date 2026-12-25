#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <dds/dds.h>
#include "RadarData.h"

#define UDP_PORT 5000
#define BUFFER_SIZE 256

static int parse_radar_packet(const char *packet, struct RadarData *data)
{
    unsigned long radar_id, speed;
    float latitude, longitude, altitude;
    char extra;

    int fields = sscanf(packet, " %lu , %f , %f , %f , %lu %c",
                        &radar_id, &latitude, &longitude,
                        &altitude, &speed, &extra);

    if (fields != 5)
        return 0;

    if (latitude < -90.0f || latitude > 90.0f ||
        longitude < -180.0f || longitude > 180.0f)
        return 0;

    data->radar_id = radar_id;
    data->latitude = latitude;
    data->longitude = longitude;
    data->altitude = altitude;
    data->speed = speed;
    return 1;
}

int main(void)
{
    int udp_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_sock < 0) {
        perror("UDP socket");
        return 1;
    }

    int reuse = 1;
    setsockopt(udp_sock, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    struct sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    local_addr.sin_port = htons(UDP_PORT);

    if (bind(udp_sock, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("UDP bind");
        close(udp_sock);
        return 1;
    }

    dds_entity_t participant = dds_create_participant(0, NULL, NULL);
    if (participant < 0) {
        fprintf(stderr, "DDS participant creation failed: %s\n",
                dds_strretcode(participant));
        close(udp_sock);
        return 1;
    }

    dds_entity_t topic = dds_create_topic(
        participant, &RadarData_desc, "RadarTopic", NULL, NULL);
    if (topic < 0) {
        fprintf(stderr, "DDS topic creation failed: %s\n",
                dds_strretcode(topic));
        dds_delete(participant);
        close(udp_sock);
        return 1;
    }

    dds_entity_t publisher = dds_create_publisher(participant, NULL, NULL);
    if (publisher < 0) {
        fprintf(stderr, "DDS publisher creation failed.\n");
        dds_delete(participant);
        close(udp_sock);
        return 1;
    }

    dds_qos_t *qos = dds_create_qos();
    dds_qset_reliability(qos, DDS_RELIABILITY_RELIABLE, DDS_SECS(5));
    dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 32);

    dds_entity_t writer = dds_create_writer(publisher, topic, qos, NULL);
    dds_delete_qos(qos);

    if (writer < 0) {
        fprintf(stderr, "DDS writer creation failed: %s\n",
                dds_strretcode(writer));
        dds_delete(participant);
        close(udp_sock);
        return 1;
    }

    printf("UDP-to-DDS gateway running.\n");
    printf("Listening on UDP port %d; publishing DDS topic RadarTopic.\n", UDP_PORT);

    for (;;) {
        char buffer[BUFFER_SIZE];
        struct sockaddr_in sender_addr;
        socklen_t sender_len = sizeof(sender_addr);

        ssize_t received = recvfrom(udp_sock, buffer, sizeof(buffer) - 1, 0,
                                    (struct sockaddr *)&sender_addr, &sender_len);
        if (received < 0) {
            if (errno == EINTR)
                continue;
            perror("recvfrom");
            continue;
        }

        buffer[received] = '\0';

        struct RadarData data;
        if (!parse_radar_packet(buffer, &data)) {
            fprintf(stderr, "Discarded invalid UDP packet from %s: %s\n",
                    inet_ntoa(sender_addr.sin_addr), buffer);
            continue;
        }

        dds_return_t status = dds_write(writer, &data);
        if (status < 0) {
            fprintf(stderr, "DDS publish failed: %s\n", dds_strretcode(status));
        } else {
            printf("UDP from %s -> DDS: ID=%lu lat=%.4f lon=%.4f alt=%.2f speed=%lu\n",
                   inet_ntoa(sender_addr.sin_addr), data.radar_id,
                   data.latitude, data.longitude, data.altitude, data.speed);
            fflush(stdout);
        }
    }

    dds_delete(participant);
    close(udp_sock);
    return 0;
}
