#pragma once

#include "..\..\common\generic.h"
#include "..\..\common\m.protocol.h"

typedef struct packet_ {
	struct packet_ * next;

	/* Network byte order */
	uint32 address;
	uint16 port;

	byte buffer[maximal_packet_length];
	uint32 length;
} packet;

typedef struct {
	byte semaphore;
	packet * first;
	packet * last;

	bool exit;
} packet_queue;

proc packet_queue_initialize(packet_queue * queue);
proc packet_queue_release(packet_queue * queue);

proc packet_queue_append(packet_queue * queue, packet * append);

/* Returns in two cases:
	1) packet retrieved (*incoming != null);
	2) queue->exit set to "true".
*/
proc packet_queue_retreive(packet_queue * queue, packet ** incoming);

proc packet_queue_exit(packet_queue * queue);
