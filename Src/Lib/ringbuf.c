#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"
#include "stm32f4xx_hal.h"
#include "ringbuf.h"
#include "string.h"


/***************************************************************************************************/
/*** This file implement a simple ring buffer that the max size is fixed to MAX_RING_BUFFER_SIZE ***/
/***************************************************************************************************/
  
struct ringbuf_t
{
    uint16_t		size;       //buffer size
	  uint16_t		mask;		//size-1

    uint16_t		w_curr_pos;         //current available position for writing
    uint16_t		r_curr_pos;        //current available position for reading
	  uint8_t		data_item_count;
	
    SemaphoreHandle_t xMutex;   
	  uint8_t*	buf_start; //buffer start position
};

int ringbuf_create(ringbuf_t** p_rb, const uint16_t size)
{
		uint16_t real_size = size;
		if(size == 0 || size > MAX_RING_BUFFER_SIZE)
		{
			real_size = MAX_RING_BUFFER_SIZE;//get the min value between size and MAX_RING_BUFFER_SIZE
		}
		if( (*p_rb = (ringbuf_t*)pvPortMalloc(sizeof(ringbuf_t))) == NULL || 
						((*p_rb)->buf_start = (uint8_t*)pvPortMalloc(real_size)) == NULL )     //malloc
		{
			return -1;
		}
		
		memset((*p_rb)->buf_start, 0x00, real_size);
		(*p_rb)->size = real_size;
		(*p_rb)->mask = real_size-1;

		(*p_rb)->w_curr_pos = 0;
		(*p_rb)->r_curr_pos = 0;
		(*p_rb)->data_item_count = 0;
		
		(*p_rb)->xMutex= xSemaphoreCreateMutex();
		
		osMutexRelease((*p_rb)->xMutex);
		return 0;
}


int ringbuf_write(ringbuf_t* p_rb, uint8_t* w_buf, uint16_t len)
{
	int index=0;
	if(0 == len)
	{
		return -1;
	}
	osMutexWait((p_rb->xMutex),osWaitForever);
	/* fisrt, write length */
	p_rb->buf_start[p_rb->w_curr_pos] = len;
	p_rb->w_curr_pos = (p_rb->mask == p_rb->w_curr_pos)? 0:(p_rb->w_curr_pos+1);
	p_rb->buf_start[p_rb->w_curr_pos] = len>>8;
	p_rb->w_curr_pos = (p_rb->mask == p_rb->w_curr_pos)? 0:(p_rb->w_curr_pos+1);
	//p_rb->w_curr_pos = ((p_rb->w_curr_pos+1) & p_rb->size)? 0:(p_rb->w_curr_pos+1);
	
	//w_curr_pos = (w_curr_pos+1) % p_rb->size;
	//w_curr_pos = (w_curr_pos+1) & (p_rb->mask);
	
	for(index = 0; index < len; index++)
	{
		p_rb->buf_start[p_rb->w_curr_pos] = w_buf[index];
		p_rb->w_curr_pos = (p_rb->mask == p_rb->w_curr_pos)? 0:(p_rb->w_curr_pos+1);
		//p_rb->w_curr_pos = ((p_rb->w_curr_pos+1) & p_rb->size)? 0:(p_rb->w_curr_pos+1);
	}
	p_rb->data_item_count++;
	
	osMutexRelease((p_rb->xMutex));
	return 0;
}


int ringbuf_read(ringbuf_t* p_rb, uint8_t* r_buf)
{
	uint16_t index=0;
	uint16_t len;
	
	osMutexWait((p_rb->xMutex),osWaitForever);
	/* firstly, read data length */
	len = p_rb->buf_start[p_rb->r_curr_pos];
	p_rb->r_curr_pos = (p_rb->mask == p_rb->r_curr_pos)? 0:(p_rb->r_curr_pos+1);
	len |= (uint16_t)p_rb->buf_start[p_rb->r_curr_pos]<<8;
	//p_rb->r_curr_pos = (p_rb->mask == p_rb->r_curr_pos)? 0:(p_rb->r_curr_pos+1);
	
	if(len == 0 || p_rb->data_item_count == 0)
	{
		osMutexRelease((p_rb->xMutex));
		return 0;
	}
	
	for(index = 0; index < len; index++)
	{
		p_rb->r_curr_pos = (p_rb->mask == p_rb->r_curr_pos)? 0:(p_rb->r_curr_pos+1);
		r_buf[index] = p_rb->buf_start[p_rb->r_curr_pos];
	}
	p_rb->r_curr_pos = (p_rb->mask == p_rb->r_curr_pos)? 0:(p_rb->r_curr_pos+1);
	p_rb->data_item_count--;
	
	
	osMutexRelease((p_rb->xMutex));
	return len;
}

uint8_t ringbuf_elements(ringbuf_t* p_rb)
{
#if		0
		uint8_t data_item_count;
		pthread_mutex_lock(&p_rb->rb_lock);
		data_item_count = p_rb->data_item_count;
		pthread_mutex_unlock(&p_rb->rb_lock);
		return data_item_count;
#endif
		return p_rb->data_item_count;
}

int ringbuf_isfull(ringbuf_t* p_rb)
{
	return ((p_rb->w_curr_pos+1) % p_rb->size == p_rb->r_curr_pos);
}

int release_ring_buf(ringbuf_t** p_rb)
{
	vPortFree((*p_rb)->buf_start);
	(*p_rb)->buf_start = NULL;
	vPortFree(*p_rb);
	*p_rb = NULL;
	return 0;
}

void clear_ringbuf(ringbuf_t* p_rb)
{
	memset(p_rb->buf_start, 0x00, p_rb->size);
	p_rb->mask = p_rb->size-1;
	p_rb->w_curr_pos = 0;
	p_rb->r_curr_pos = 0;
	p_rb->data_item_count = 0;

}

