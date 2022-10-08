#pragma once

#include "..\..\common\generic.h"

/*	RDS - Reliable Datagram Sockets. RDP - Reliable Datagram Protocol.

	This is custom realization of reliable datagrams through UDP packets of minimal length.

	UDP packets of length 508 bytes are used as transport. This length gives absence of problems with fragmentation.
	According to RFC 791, all hosts in IPv4 have to accept packets up to 576 bytes.
	60 bytes - maximum length of IPv4 header. 8 bytes - length of UDP header.
	576 - 60 - 8 = 508 bytes.

	This protocol ensures delivering of datagrams by resending and receiving of confirmations.
	Order of arrival is not defined, every datagram is transmitted independently.
	It gives absence problems of TCP - when one lost packet can break whole connection.
	If you need ordering logic, you have to realize it on higher-level protocol.

	Small datagram is transmitted by one transporting UDP packet.
	Long datagram is splitted and transmitted by parts. Receiving RD Socket reassembles it to whole datagram.
*/

/* Opaque pointer to RD Socket */
typedef generic * rds_handle;

/*	Maximal length of datagram that can be transmitted through RDS, in bytes.
	If you need to transmit longer data - you have to realize it on higher-level protocol.
*/
#define rds_maximal_length (10000)

/*	"accumulators_count" - count of accumulators for incompleted segmented datagrams.
	"sending_count" - count of sending threads and sending tasks.
	"receiving_count" - count of receiving threads.

	Client, usually, needs defaults of them. Server's socket has more intense traffic. It needs multiple
	sending and receiving threads. It needs greater count of accumulators. When first segment of segmented datagram
	comes, RD Socket starts accumulation of segments for this datagram. During certain time this incomplete
	datagram is stored in a chain. For avoiding enorme length of this chain in server sockets (that makes search
	very slow), it is divided on "accumulator_count" parts.
*/
rds_handle rds_create(const uint32 accumulators_count = 20, const uint32 sending_count = 1, const uint32 receiving_count = 1);

bool rds_close(rds_handle rds);

bool rds_bind(rds_handle rds, const uint32 address = 0, const uint16 port = 0);

bool rds_send(rds_handle rds, const uint32 address, const uint16 port, const byte * datagram, const uint32 length);

bool rds_send_alive(rds_handle rds, const uint32 address, const uint16 port);
