#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <dds/dds.h>
#include "ChatMessage.h"

#define MAX_SAMPLES 16
#define MESSAGE_SIZE 256

static dds_entity_t participant;
static dds_entity_t writer;
static dds_entity_t reader;
static unsigned long my_id;

static void *receive_messages(void *arg)
{
    (void)arg;

    void *samples[MAX_SAMPLES] = {0};
    dds_sample_info_t infos[MAX_SAMPLES];

    while (1) {
        dds_return_t n = dds_take(
            reader, samples, infos, MAX_SAMPLES, MAX_SAMPLES
        );

        if (n < 0) {
            fprintf(stderr, "\nDDS receive error: %s\n",
                    dds_strretcode(n));
            usleep(100000);
            continue;
        }

        for (dds_return_t i = 0; i < n; i++) {
            if (infos[i].valid_data) {
                const ChatMessage *msg = (const ChatMessage *)samples[i];

                /* Ignore messages published by this same program. */
                if (msg->sender_id != my_id) {
                    printf("\n[Computer %lu]: %s\n> ",
                           msg->sender_id,
                           msg->message ? msg->message : "");
                    fflush(stdout);
                }
            }
        }

        if (n > 0) {
            dds_return_loan(reader, samples, n);
        }
    }

    return NULL;
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <computer_id>\n", argv[0]);
        fprintf(stderr, "Use ID 1 on Computer A and ID 2 on Computer B.\n");
        return 1;
    }

    char *end = NULL;
    my_id = strtoul(argv[1], &end, 10);
    if (end == argv[1] || *end != '\0' || my_id == 0) {
        fprintf(stderr, "Computer ID must be a positive integer.\n");
        return 1;
    }

    participant = dds_create_participant(0, NULL, NULL);
    if (participant < 0) {
        fprintf(stderr, "Participant creation failed: %s\n",
                dds_strretcode(participant));
        return 1;
    }

    dds_entity_t topic = dds_create_topic(
        participant, &ChatMessage_desc, "ChatTopic", NULL, NULL
    );
    if (topic < 0) {
        fprintf(stderr, "Topic creation failed: %s\n",
                dds_strretcode(topic));
        dds_delete(participant);
        return 1;
    }

    dds_qos_t *qos = dds_create_qos();
    dds_qset_reliability(qos, DDS_RELIABILITY_RELIABLE, DDS_SECS(5));
    dds_qset_history(qos, DDS_HISTORY_KEEP_LAST, 32);

    dds_entity_t publisher = dds_create_publisher(participant, NULL, NULL);
    dds_entity_t subscriber = dds_create_subscriber(participant, NULL, NULL);

    if (publisher < 0 || subscriber < 0) {
        fprintf(stderr, "Publisher/subscriber creation failed.\n");
        dds_delete_qos(qos);
        dds_delete(participant);
        return 1;
    }

    writer = dds_create_writer(publisher, topic, qos, NULL);
    reader = dds_create_reader(subscriber, topic, qos, NULL);
    dds_delete_qos(qos);

    if (writer < 0 || reader < 0) {
        fprintf(stderr, "DataWriter/DataReader creation failed.\n");
        dds_delete(participant);
        return 1;
    }

    pthread_t receiver_thread;
    if (pthread_create(&receiver_thread, NULL, receive_messages, NULL) != 0) {
        fprintf(stderr, "Could not start receiver thread.\n");
        dds_delete(participant);
        return 1;
    }
    pthread_detach(receiver_thread);

    printf("DDS chat started as Computer %lu.\n", my_id);
    printf("Type a message and press Enter. Type /quit to exit.\n\n> ");
    fflush(stdout);

    char input[MESSAGE_SIZE];

    while (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\r\n")] = '\0';

        if (strcmp(input, "/quit") == 0) {
            break;
        }

        if (input[0] == '\0') {
            printf("> ");
            fflush(stdout);
            continue;
        }

        ChatMessage msg;
        msg.sender_id = my_id;
        msg.message = input;

        dds_return_t status = dds_write(writer, &msg);
        if (status < 0) {
            fprintf(stderr, "DDS send failed: %s\n",
                    dds_strretcode(status));
        }

        printf("> ");
        fflush(stdout);
    }

    printf("\nClosing DDS chat...\n");
    dds_delete(participant);
    return 0;
}
