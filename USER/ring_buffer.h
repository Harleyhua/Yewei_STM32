#ifndef __RingBuffer_h
#define __RingBuffer_h

#ifdef __cplusplus
 extern "C" {
#endif
	 
#define TestOnPC
#undef TestOnPC
/* Includes ------------------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
typedef struct {
    char *buffer;
    int length;
    int start;
    int end;
} RingBuffer;
	 
/* Exported constants --------------------------------------------------------*/
#define RingBuffer_Puts										RingBuffer_Write
#define RingBuffer_Gets										RingBuffer_Read

/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */
RingBuffer* RingBuffer_Create(RingBuffer *p_rb, char* p_buffer, int lastIndex);
int RingBuffer_Write(RingBuffer *p_rb, char *data, int length);
int RingBuffer_Read(RingBuffer *p_rb, char *target, int amount);
int RingBuffer_IsFull(RingBuffer *p_rb);
int RingBuffer_IsEmpty(RingBuffer *p_rb);
int RingBuffer_AvailableData(RingBuffer *p_rb);
int RingBuffer_AvailableSpace(RingBuffer *p_rb);
void RingBuffer_FlushToEmpty(RingBuffer *p_rb);

#ifdef __cplusplus
}
#endif

#endif /* __RingBuffer_h */

