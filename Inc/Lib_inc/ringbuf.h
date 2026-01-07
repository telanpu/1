#ifndef _RINGBUF_H_
#define _RINGBUF_H_

#include "stdint.h"

#define		MAX_RING_BUFFER_SIZE		4200


typedef struct ringbuf_t ringbuf_t;

int ringbuf_create(ringbuf_t** p_rb, const uint16_t size);

int ringbuf_write(ringbuf_t* p_rb, uint8_t* w_buf, uint16_t len);

int ringbuf_read(ringbuf_t* p_rb, uint8_t* r_buf);

uint8_t ringbuf_elements(ringbuf_t* p_rb);

int ringbuf_isfull(ringbuf_t* p_rb);

int release_ring_buf(ringbuf_t** p_rb);
void clear_ringbuf(ringbuf_t* p_rb);

#endif /* _RINGBUF_H_ */

/** @} */
/** @} */

