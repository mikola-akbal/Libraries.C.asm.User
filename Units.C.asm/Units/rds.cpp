#define _CRT_SECURE_NO_WARNINGS




namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif
}




#include "Generic.h"
#include "errors.h"
#include "memory.h"
#include "sockets.h"
#include "strings.h"
#include "threads.h"
#include "Критическая_Секция.h"
#include "events.h"
#include "time.h"
#include "Генератор_Криптографически_Сильных_Случайных_Чисел.h"
#include "Interlocked.h"
#include "Байтовый_Замок.h"
#include "rds.h"




/* Maximal length of transporting UDP packet */
#define transport_maximal_length (508)




typedef struct sending_packet_
{
	/* Pointers to previous and next packets in a chain */
	struct sending_packet_ * previous;
	struct sending_packet_ * next;
	/* Time of packet creation and last sending, milliseconds since Unix Epoch */
	uint64 creation;
	uint64 last_send;
	/* Destination address and port */
	uint32 address;
	uint16 port;
	/* Length of packet */
	uint32 Length;
	/* Packet buffer */
	byte buffer[transport_maximal_length];
} sending_packet;




/*	Sending task contains current list of packets for resending.
	Packets are added to this list by rds_send().
	Packets and removed from this list in two cases: 1) timeout; 2) receiving of confirmation.
*/
typedef struct sending_task_
{
	/* critical_section guarding sending task */
	Критическая_Секция::Тело critical_section;
	/* Pointer to first packet in a chain */
	sending_packet * first;
	/* Sleeping event */
	event_handle event;
	/* Exit signal */
	bool exit;
} sending_task;




/*	Sending thread repeats unconfirmed packets during this time, milliseconds.

*/
#define sending_live (15 * 60 * 1000)

/*	Incoming packet.

*/
typedef struct incoming_packet_ {
	/* Pointer to next packet in a chain */
	struct incoming_packet_ * next;
	/* Source address and port */
	uint32 address;
	uint16 port;
	/* Length of packet */
	uint32 Length;
	/* Packet buffer */
	byte buffer[transport_maximal_length];
} incoming_packet;




/*	Segmented datagram.

*/
typedef struct segmented_datagram_
{
	/* Pointers to previous and next datagram in a chain */
	struct segmented_datagram_ * previous;
	struct segmented_datagram_ * next;
	/* Time when first segment of datagram came, milliseconds since Unix Epoch */
	uint64 first_arrived;
	/* Pointer to first packet in a chain */
	incoming_packet * first;
} segmented_datagram;




/*	Datagram accumulator.
	Accumulates incomplete segmented datagrams.
*/
typedef struct datagram_accumulator_
{
	/* critical_section, guarding accumulator */
	Критическая_Секция::Тело critical_section;
	/* Pointer to first segmented datagram in a chain */
	segmented_datagram * first;
} datagram_accumulator;




/*	For avoiding duplication of datagrams, information about recent incoming datagrams is stored
	in internal tables during this time, milliseconds.
*/
#define recent_live (sending_live + 5 * 60 * 1000)




/*	Recent one record.

*/
typedef struct recent_one_record_ {
	/*	Time of first incoming one with this { address, port, id }, milliseconds since Unix Epoch.
		Empty record is marked by 0.
	*/
	uint64 time;
	/* Source address and port */
	uint32 address;
	uint16 port;
	/* one's id */
	uint32 id;
} recent_one_record;

#define last_ones_records_per_page_count (100)

/* Page of last ones */
typedef struct last_ones_page_ {
	/* Pointers to previous and next page in a chain */
	struct last_ones_page_ * previous;
	struct last_ones_page_ * next;
} last_ones_page;

/*	RD Socket engine.
	"rds_handle" is opaque pointer to this structure.
*/
typedef struct {
	/* Socket for sending and receiving */
	socket_handle socket;
	/* Sending */
	struct sending_ {
		/* Each sending packet is marked by ID that is uint32.
		   It is initialized by random() when socket is created.
		   It is incremented atomically for each next packet.
		   It is wrapped round to 0 when reaches limit of uint32 range.
		*/
		uint32 id;
		/* Count of sending threads and sending tasks */
		uint32 count;
		/* Array of sending tasks */
		sending_task * tasks;
		/* Index of task for taking by threads on startup.
		   Thread function can take only one argument. We pass pointer to RD Socket.
		   Thread function takes unique index of task by atomic increment of this member.
		*/
		uint32 task_index;
		/* Array of sending threads handles */
		thread_handle * threads;
	} sending;
	/* Receiving */
	struct receiving_ {
		/* Count of accumulators */
		uint32 accumulators_count;
		/* Array of accumulators */
		datagram_accumulator * accumulators;
		/* Count of threads */
		uint32 threads_count;
		/* Array of threads handles */
		thread_handle * threads;
	} receiving;
	/* Ready packets */
	struct ready_ {
		/* Ones - small, one packet datagrams */
		struct ones_ {
			/* Semaphore guarding queue */
			byte semaphore;
			/* Pointers to first and last packets in a chain */
			incoming_packet * first;
			incoming_packet * last;
		} ones;
		/* Segments - long, segmented datagrams */
		struct segmented_ {
			/* Semaphore guarding queue */
			byte semaphore;
			/* Pointers to first and last segmented datagram in a chain */
			segmented_datagram * first;
			segmented_datagram * last;
		} segmented;
	} ready;
} rds_engine;

/*	Versions of RD Sockets.
	Current version is 0.
*/
#define rds_version_0 (0x00)

/*	First byte of every packet is always "version", for all versions.
	Packet format is version-dependent. Current code implements version 0.
*/

/*	Second byte is always "type".
*/

/*	Packet "proof":

	|    00   |  00  | XX.XX.XX.XX |

	| version | type |      ID     |

	Destination RD Socket proofs by this packet that packet was received.
	"ID" - received packet's ID, uint32, Intel byte order.
*/
#define proof (0x00)

/*	One packet:

	|    00   |  01  | XX.XX.XX.XX | XX.XX.....XX.XX   |

	| version | type |      ID     |   datagram body   |

	When datagram is small, it is transmitted by one packet.
	"ID" - ID of this packet, uint32, Intel byte order.
	"datagram body" - 1...502 bytes.
*/
#define one (0x01)
#define one_maximal_length (502)

/*	Segment proof:

	|    00   |  03  | XX.XX.XX.XX |   XX  |

	| version | type |      ID     | index |

	Proofs that segment was received.
	"ID" - ID of datagram, uint32, Intel byte order.
	"index" - index of segment, uint8.
*/
#define segment_proof (0x02)

/*	When datagram is long, it is splitted on segments:

	|----------|----------|----------|----------|----|

	Each segment it transmitted individually:

	|    00   |  02  | XX.XX.XX.XX |   XX  |   XX  | XX.XX...XX.XX |

	| version | type |      ID     | index | count |  segment body |

	"ID" - ID, assigned for initial (whole) datagram, uint32, Intel byte order.
	"index" - index of this segment, uint8.
	"count" - count of segments, uint8.

	Receiver accumulates incoming segments, and - when it received all -
	assembles them to whole datagram and returns to caller of receive().
*/
#define segment (0x03)
#define segment_maximal_length (500)

/*	Current version uses "uint8" for count and index of segments.
	That's why, "rds_maximal_length" can not be longer than (segment_maximal_length * 255).
	Let's check it here for avoiding undetected break of algorithm with possible changes of this parameter in a future.
*/
#if(rds_maximal_length > segment_maximal_length * 255)
	#error "rds_maximal_length" can not be longer than (segment_maximal_length * 255)
#endif

/*	Alive packet.

	|    00   |  04  |

	| version | type |

	It is sent by clients for keeping UDP rule in NAT alive. Receiver does nothing when this packet comes in.
*/
#define alive (0x04)

/* Task's critical_section must be locked */
static
proc
sending_packet_exclude_and_release(sending_task * task, sending_packet * packet){
	if(packet->previous) packet->previous->next = packet->next;
	else task->first = packet->next;

	if(packet->next) packet->next->previous = packet->previous;

	memory_free(packet);
}

/* Task's critical_section must be locked */
static
proc
sending_packet_include(sending_task * task, sending_packet * packet){
	packet->previous = null;
	packet->next = task->first;
	if(task->first) task->first->previous = packet;
	task->first = packet;
}

inlay
uint64
send_interval_for_age(const uint64 age){
	if(age <       500) return       200;
	if(age <  2 * 1000) return       500;
	if(age < 10 * 1000) return  2 * 1000;
	if(age < 50 * 1000) return 10 * 1000;

	/*	NAT keeps UDP rule during short time. Typical timeouts are: 30, 60, 180 seconds.
		Let's set maximal interval less than typical minimal timeout - for avoiding changing of address in NAT.
	*/
	return 25 * 1000;
}

/*	Sending task index depends certaintly from packet's "id".
	send() thread and receiving threads know where to place it and where to look for it.
*/
inlay
sending_task *
sending_task_for_id(rds_engine * rds, const uint32 id){
	/* Cyclic rounding packets through tasks */
	return &rds->sending.tasks[id % rds->sending.count];
}




static
uint32
sending(rds_engine * rds)
{
	uint32 task_index = Interlocked::Инкремент(&rds->sending.task_index);

	// После замены atomic_32_increment (возвращавшей начальное значение)
	// на Interlocked::Инкремент (возвращающей результат инкремента)
	task_index--;

	sending_task * task = &rds->sending.tasks[task_index];

	while(true){
		Критическая_Секция::Занять(&task->critical_section);

		uint64 current_time;
		if(milliseconds_since_unix_epoch(&current_time)){
			sending_packet * current_packet = task->first;

			while(current_packet){
				if(task->exit) break;

				if(!milliseconds_since_unix_epoch(&current_time)) { error("RDS.sending() - error in milliseconds_since_unix_epoch() - 2"); }

				uint64 age = current_time - current_packet->creation;
				if(age > sending_live){
					sending_packet * next = current_packet->next;
					sending_packet_exclude_and_release(task, current_packet);
					current_packet = next;
					continue;
				}

				uint64 elapsed = current_time - current_packet->last_send;
				if(elapsed > send_interval_for_age(age)){
					if(socket_send_to(rds->socket, current_packet->address, current_packet->port, current_packet->buffer, current_packet->Length)){
						current_packet->last_send = current_time;
					}
					else { error("RDS.sending() - error in socket_send_to()"); }
				}

				current_packet = current_packet->next;
			}
		}
		else { error("RDS.sending() - error in milliseconds_since_unix_epoch() - 1"); }

		Критическая_Секция::Освободить(&task->critical_section);

		if(!event_wait(task->event, 200)) { error("RDS.sending() - error in event_wait()"); }
		if(task->exit) return 0;
	}
}

static
proc
incoming_proof(rds_engine * rds, const uint32 address, const uint16 port, const uint32 id){
	sending_task * task = sending_task_for_id(rds, id);

	Критическая_Секция::Занять(&task->critical_section);

	sending_packet * current_packet = task->first;

	while(current_packet){
		if(task->exit) break;

		if(current_packet->buffer[1] == one){
			if(*(uint32 *)(current_packet->buffer + 2) == id){
				if(current_packet->address == address){
					if(current_packet->port == port){
						sending_packet_exclude_and_release(task, current_packet);
						break;
					}
				}
			}
		}

		current_packet = current_packet->next;
	}

	Критическая_Секция::Освободить(&task->critical_section);
}

static
bool
send_proof(rds_engine * rds, const uint32 address, const uint16 port, const uint32 id){
	byte packet[6];
	packet[0] = rds_version_0;
	packet[1] = proof;
	*(uint32 *)(packet + 2) = id;

	if(!socket_send_to(rds->socket, address, port, packet, 6)){
		error("RDS.send_proof() - error in socket_send_to()");
		return false;
	}

	return true;
}




/* Must attach packet to chain or free it */
static
proc
incoming_one(rds_engine * rds, incoming_packet * packet)
{
	uint32 address = packet->address;
	uint16 port = packet->port;
	uint32 id = *(uint32 *)(packet->buffer + 2);

	byte * semaphore = &rds->ready.ones.semaphore;
	incoming_packet ** first = &rds->ready.ones.first;
	incoming_packet ** last = &rds->ready.ones.last;

	Байтовый_Замок::Занять(semaphore);

	if(*last) (*last)->next = packet;
	else *first = packet;

	*last = packet;

	Байтовый_Замок::Освободить(semaphore);

	if(!send_proof(rds, address, port, id)){
		error("RDS.incoming_one() - error in socket_send_to()");
	}
}




static
proc
incoming_segment_proof(rds_engine * rds, const uint32 address, const uint16 port, const uint32 id, const uint8 index)
{
	sending_task * task = sending_task_for_id(rds, id);

	Критическая_Секция::Занять(&task->critical_section);

	sending_packet * current_packet = task->first;

	while(current_packet){
		if(task->exit) break;

		if(current_packet->buffer[1] == segment){
			if(current_packet->buffer[6] == index){
				if(*(uint32 *)(current_packet->buffer + 2) == id){
					if(current_packet->address == address){
						if(current_packet->port == port){
							sending_packet_exclude_and_release(task, current_packet);
							break;
						}
					}
				}
			}
		}

		current_packet = current_packet->next;
	}

	Критическая_Секция::Освободить(&task->critical_section);
}

/*	Datagram accumulator index depends certaintly from datagram's "id".
	receiving() thread knows where to look for and where to place new incoming segment.
*/
inlay
datagram_accumulator *
datagram_accumulator_for_address_port_id(rds_engine * rds, const uint32 address, const uint16 port, const uint32 id){
	return &rds->receiving.accumulators[(swap32(address) + swap16(port) + id) % rds->receiving.accumulators_count];
}

static
bool
send_segment_proof(rds_engine * rds, const uint32 address, const uint16 port, const uint32 id, const uint8 index){
	byte packet[7];
	packet[0] = rds_version_0;
	packet[1] = segment_proof;
	*(uint32 *)(packet + 2) = id;
	packet[6] = index;

	if(!socket_send_to(rds->socket, address, port, packet, 7)){
		error("RDS.send_segment_proof() - error in socket_send_to()");
		return false;
	}

	return true;
}

/* Must attach packet to chain or free it */
static
proc
incoming_segment(rds_engine * rds, incoming_packet * packet){
	uint32 id = *(uint32 *)(packet->buffer + 2);
	uint32 address = packet->address;
	uint16 port = packet->port;
	datagram_accumulator * accumulator = datagram_accumulator_for_address_port_id(rds, address, port, id);
	Критическая_Секция::Занять(&accumulator->critical_section);

	do {
		uint8 count = packet->buffer[7];
		segmented_datagram * datagram = null;

		segmented_datagram * current_datagram = accumulator->first;
		while(current_datagram){
			if(*(uint32 *)(current_datagram->first->buffer + 2) == id){
				if(current_datagram->first->buffer[7] == count){
					if(current_datagram->first->address == address){
						if(current_datagram->first->port == port){
							datagram = current_datagram;
							break;
						}
					}
				}
			}

			current_datagram = current_datagram->next;
		}

		if(!datagram){
			datagram = (segmented_datagram *)memory_allocate(sizeof(segmented_datagram));
			if(!datagram){
				error("RDS.incoming_segment() - error in memory_allocate()");
				memory_free(packet);
				break;
			}

			if(!milliseconds_since_unix_epoch(&datagram->first_arrived)){
				error("RDS.incoming_segment() - error in milliseconds_since_unix_epoch()");
				datagram->first_arrived = 0;
			}

			if(accumulator->first) accumulator->first->previous = datagram;
			datagram->next = accumulator->first;
			accumulator->first = datagram;
			datagram->previous = null;

			datagram->first = null;
		}

		uint8 index = packet->buffer[6];
		bool contains = false;

		incoming_packet * current_packet = datagram->first;
		while(current_packet){
			if(current_packet->buffer[6] == index){
				contains = true;
				break;
			}

			current_packet = current_packet->next;
		}

		if(contains){
			memory_free(packet);
		}
		else {
			packet->next = datagram->first;
			datagram->first = packet;
		}

		if(!send_segment_proof(rds, address, port, id, index)){
			error("RDS.incoming_segment() - error in send_segment_proof()");
		}


	} while(null);

	Критическая_Секция::Освободить(&accumulator->critical_section);
}

static
uint32
receiving(rds_engine * rds){
	incoming_packet * packet = null;
	while(true){
		if(!packet) packet = (incoming_packet *)memory_allocate(sizeof(incoming_packet));
		if(!packet){
			error("RDS.receiving() - error in memory_allocate()");
			thread_sleep(20);
			continue;
		}

		packet->Length = transport_maximal_length;
		if(!socket_receive_from(rds->socket, &packet->address, &packet->port, packet->buffer, &packet->Length)){
			error("RDS.receiving() - error in socket_receive_from()");
			continue;
		}

		/* Every packet must have "version" and "type" */
		if(packet->Length < 2) continue;

		/* "version" must be 0 */
		if(packet->buffer[0] != rds_version_0) continue;

		/* Switch by "type" */
		switch(packet->buffer[1]){
			case proof: {
				if(packet->Length == 6) { incoming_proof(rds, packet->address, packet->port, *(uint32 *)(packet->buffer + 2)); }
				break;
			}
			case one: {
				/* Must be at least 1 byte of payload */
				if(packet->Length >= 7){
					incoming_one(rds, packet);
					packet = null;
				}
				break;
			}
			case segment_proof: {
				if(packet->Length == 7) { incoming_segment_proof(rds, packet->address, packet->port, *(uint32 *)(packet->buffer + 2), packet->buffer[6]); }
				break;
			}
			case segment: {
				/* Must be at least 1 byte of payload */
				if(packet->Length >= 9){
					/* "count" must be 2 and more */
					if(packet->buffer[7] >= 2){
						/* "index" must be less than "count" */
						if(packet->buffer[6] < packet->buffer[7]){
							incoming_segment(rds, packet);
							packet = null;
						}
					}
				}
				break;
			}
			case alive: { break; } /* Do nothing - this packet is only for keeping alive UDP rule in NAT */
		}
	}
}

inlay
bool
sending_task_initialize(sending_task * task)
{
	Критическая_Секция::Инициализировать(&task->critical_section);

	task->first = null;

	task->event = event_create();
	if(!task->event){
		error("sending_task_initialize() - error in event_create()");
		return false;
	}

	task->exit = false;

	return true;
}

inlay
proc
datagram_accumulator_initialize(datagram_accumulator * accumulator){
	Критическая_Секция::Инициализировать(&accumulator->critical_section);
	accumulator->first = null;
}

rds_handle
rds_create(const uint32 accumulators_count, const uint32 sending_count, const uint32 receiving_count){
	rds_handle result = null;
	rds_engine * rds = null;

	do {
		if(accumulators_count == 0 || sending_count == 0 || receiving_count == 0){
			error("rds_create() - wrong parameter, parameter can not be 0 (accumulators_count, sending_count, receiving_count)");
			break;
		}

		uint64 common_length = sizeof(rds_engine)
							 + sizeof(sending_task)         * sending_count			/* sending.tasks[]; */
							 + sizeof(thread_handle)        * sending_count			/* sending.threads[]; */
							 + sizeof(datagram_accumulator) * accumulators_count	/* receiving.accumulators[]; */
							 + sizeof(thread_handle)        * receiving_count		/* receiving.threads[]; */
							 ;

		byte * common = memory_allocate((uint)common_length);
		if(!common){
			error("rds_create() - error in memory_allocate()");
			break;
		}

		Framework::memset(common, 0, (uint)common_length);

		uint offset = 0;

		rds = (rds_engine *)(common + offset);
		offset += sizeof(rds_engine);

		rds->sending.tasks = (sending_task *)(common + offset);
		offset += sizeof(sending_task) * sending_count;

		rds->sending.threads = (thread_handle *)(common + offset);
		offset += sizeof(thread_handle) * sending_count;

		rds->receiving.accumulators = (datagram_accumulator *)(common + offset);
		offset += sizeof(datagram_accumulator) * accumulators_count;

		rds->receiving.threads = (thread_handle *)(common + offset);
		/* offset += sizeof(thread_handle) * receiving_count; */

		rds->sending.count = sending_count;
		rds->receiving.accumulators_count = accumulators_count;
		rds->receiving.threads_count = receiving_count;

		rds->socket = socket_create(ipv4, datagram, udp);
		if(!rds->socket){
			error("rds_create() - error in socket_create()");
			break;
		}

		rds->sending.id = Генератор_Криптографически_Сильных_Случайных_Чисел::Получить_Uint32();

		bool nested_break = false;
		for(uint32 index = 0; index < sending_count; index++){
			if(!sending_task_initialize(&rds->sending.tasks[index])){
				error("rds_create() - error in sending_task_initialize()");
				nested_break = true;
				break;
			}
		}
		if(nested_break) break;

		rds->sending.task_index = 0;

		for(uint32 index = 0; index < sending_count; index++){
			rds->sending.threads[index] = thread_create((thread_function)sending, rds);
			if(!rds->sending.threads[index]){
				error("rds_create() - error in thread_create(sending). index = ", index);
				nested_break = true;
				break;
			}
		}
		if(nested_break) break;

		for(uint32 index = 0; index < accumulators_count; index++){
			datagram_accumulator_initialize(&rds->receiving.accumulators[index]);
		}

		for(uint32 index = 0; index < receiving_count; index++){
			rds->receiving.threads[index] = thread_create((thread_function)receiving, rds);
			if(!rds->receiving.threads[index]){
				error("rds_create() - error in thread_create(receiving). index = ", index);
				nested_break = true;
				break;
			}
		}
		if(nested_break) break;

		result = (rds_handle)rds;
	} while(null);

	if(!result) rds_close((rds_handle)rds);

	return result;
}

bool
rds_close(rds_handle rds){
	if(!rds) return true;

	return true;
}

bool
rds_bind(rds_handle rds, const uint32 address, const uint16 port){
	if(!socket_bind(((rds_engine *)rds)->socket, address, port)){
		error("rds_bind() - error in socket_bind()");
		return false;
	}

	return true;
}

static
bool
rds_send_one(rds_engine * rds, const uint32 address, const uint16 port, const byte * datagram, const uint32 Length){
	bool result = false;

	sending_packet * packet = null;

	do {
		packet = (sending_packet *)memory_allocate(sizeof(sending_packet));
		if(!packet){
			error("rds_send_one() - error in memory_allocate()");
			break;
		}

		packet->address = address;
		packet->port = port;

		packet->buffer[0] = rds_version_0;
		packet->buffer[1] = one;

		uint32 id = Interlocked::Инкремент(&rds->sending.id);

		// После замены atomic_32_increment (возвращавшей начальное значение)
		// на Interlocked::Инкремент (возвращающей результат инкремента)
		id--;

		*(uint32 *)(packet->buffer + 2) = id;

		Framework::memcpy(packet->buffer + 6, datagram, Length);

		packet->Length = 6 + Length;

		sending_task * task = sending_task_for_id(rds, id);

		Критическая_Секция::Занять(&task->critical_section);

		sending_packet_include(task, packet);

		if(!milliseconds_since_unix_epoch(&packet->creation)){
			error("rds_send_one() - error in milliseconds_since_unix_epoch()");
			packet->creation = 0;
		}

		if(socket_send_to(rds->socket, packet->address, packet->port, packet->buffer, packet->Length)){
			packet->last_send = packet->creation;
		}
		else {
			error("rds_send_one() - error in socket_send_to()");
			packet->last_send = 0;
		}

		Критическая_Секция::Освободить(&task->critical_section);

		result = true;
	} while(null);

	if(!result) memory_free(packet);

	return result;
}

static
bool
rds_send_segments(rds_engine * rds, const uint32 address, const uint16 port, const byte * datagram, const uint32 Length){
	bool result = false;

	/* These variables are initialized immidiately in do { } */
	uint8 count;
	sending_packet * packets[255]; /* Fields "count" and "index" are uint8, and 255 is maximal count of segments in version 0 */

	do {
		/* 2...20 with current value "rds_maximal_length" (10000) */
		count = (uint8)(Length / segment_maximal_length);
		if(Length % segment_maximal_length) count++;

		Framework::memset(packets, 0, sizeof(sending_packet *) * count);

		bool nested_break = false;
		for(uint8 index = 0; index < count; index++){
			packets[index] = (sending_packet *)memory_allocate(sizeof(sending_packet));
			if(!packets[index]){
				error("rds_send_segments() - error in memory_allocate()");
				nested_break = true;
				break;
			}
		}
		if(nested_break) break;

		uint32 id = Interlocked::Инкремент(&rds->sending.id);

		// После замены atomic_32_increment (возвращавшей начальное значение)
		// на Interlocked::Инкремент (возвращающей результат инкремента)
		id--;

		for(uint8 index = 0; index < count; index++){
			packets[index]->address = address;
			packets[index]->port = port;

			packets[index]->buffer[0] = rds_version_0;
			packets[index]->buffer[1] = segment;

			*(uint32 *)(packets[index]->buffer + 2) = id;

			packets[index]->buffer[6] = index;
			packets[index]->buffer[7] = count;

			uint32 segment_length;
			if(index != count - 1) segment_length = segment_maximal_length;
			else segment_length = Length - index * segment_maximal_length;

			Framework::memcpy(packets[index]->buffer + 8, datagram + index * segment_maximal_length, segment_length);

			packets[index]->Length = 8 + segment_length;
		}

		sending_task * task = sending_task_for_id(rds, id);

		Критическая_Секция::Занять(&task->critical_section);

		for(uint8 index = 0; index < count; index++){
			sending_packet_include(task, packets[index]);

			if(!milliseconds_since_unix_epoch(&packets[index]->creation)){
				error("rds_send_segments() - error in milliseconds_since_unix_epoch()");
				packets[index]->creation = 0;
			}

			if(socket_send_to(rds->socket, packets[index]->address, packets[index]->port, packets[index]->buffer, packets[index]->Length)){
				packets[index]->last_send = packets[index]->creation;
			}
			else {
				error("rds_send_segments() - error in socket_send_to()");
				packets[index]->last_send = 0;
			}
		}

		Критическая_Секция::Освободить(&task->critical_section);

		result = true;
	} while(null);

	if(!result){
		for(uint8 index = 0; index < count; index++){
			memory_free(packets[index]);
		}
	}

	return result;
}

bool
rds_send(rds_handle rds, const uint32 address, const uint16 port, const byte * datagram, const uint32 Length){
	if(Length == 0){
		error("rds_send() - Length can not be 0");
		return false;
	}

	if(Length > rds_maximal_length){
		error("rds_send() - Length > rds_maximal_length. Length = ", Length);
		return false;
	}

	if(Length <= one_maximal_length){
		if(!rds_send_one((rds_engine *)rds, address, port, datagram, Length)){
			error("rds_send() - error in rds_send_one()");
			return false;
		}

		return true;
	}

	if(!rds_send_segments((rds_engine *)rds, address, port, datagram, Length)){
		error("rds_send() - error in rds_send_segments()");
		return false;
	}

	return true;
}

bool
rds_send_alive(rds_handle rds, const uint32 address, const uint16 port){
	byte buffer[2];
	buffer[0] = rds_version_0;
	buffer[1] = alive;

	if(!socket_send_to(((rds_engine *)rds)->socket, address, port, buffer, 2)){
		error("rds_send_alive() - error in socket_send_to()");
		return false;
	}

	return true;
}

bool
rds_receive(rds_handle rds, uint32 * address, uint16 * port, byte * datagram, uint32 * Length){
	return true;
}
