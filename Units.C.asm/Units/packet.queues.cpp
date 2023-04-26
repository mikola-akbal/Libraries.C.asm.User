#include "memory.h"
#include "Байтовый_Замок.h"
#include "threads.h"
#include "packet.queues.h"




proc
packet_queue_initialize(packet_queue * queue)
{
	queue->semaphore = Байтовый_Замок::Свободен;

	queue->first = null;

	queue->last = null;

	queue->exit = false;
}




static
proc
packet_queue_clear(packet_queue * queue){
	packet * current;

	Байтовый_Замок::Занять(&queue->semaphore);

	current = queue->first;
	queue->first = null;
	queue->last = null;

	Байтовый_Замок::Освободить(&queue->semaphore);

	while(current){
		packet * next = current->next;
		memory_free(current);
		current = next;
	}
}

proc
packet_queue_release(packet_queue * queue){
	packet_queue_clear(queue);
}

proc
packet_queue_append(packet_queue * queue, packet * append){
	append->next = null;

	Байтовый_Замок::Занять(&queue->semaphore);

	if(queue->last) queue->last->next = append;
	else queue->first = append;

	queue->last = append;

	Байтовый_Замок::Освободить(&queue->semaphore);
}

proc
packet_queue_retreive(packet_queue * queue, packet ** incoming){
	*incoming = null;
	uint32 iteration = 0;

	while(true){
		if(queue->exit) return;

		Байтовый_Замок::Занять(&queue->semaphore);

		if(queue->first){
			*incoming = queue->first;
			queue->first = queue->first->next;
		}

		Байтовый_Замок::Освободить(&queue->semaphore);

		if(*incoming) return;

		if(iteration < 10){
			iteration++;
		}
		else if(iteration < 100){
			thread_yield();
			iteration++;
		}
		else if(iteration < 1000){
			thread_sleep(1);
			iteration++;
		}
		else if(iteration < 10000){
			thread_sleep(10);
			iteration++;
		}
		else {
			thread_sleep(50);
		}
	}
}

proc
packet_queue_exit(packet_queue * queue){
	queue->exit = true;
}
