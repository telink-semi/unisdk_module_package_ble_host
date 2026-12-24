#include <stdint.h>
#include <stddef.h>
#include <stdatomic.h>

typedef struct ring_buf {
    uint8_t      *buffer;
    size_t        capacity;     // total capacity in bytes
    atomic_size_t head;         // read index
    atomic_size_t tail;         // write index
} ring_buf_t;

ring_buf_t *ring_buf_init(size_t capacity);
size_t ring_buf_get_count(ring_buf_t *rb);
size_t ring_buf_get_free_space(ring_buf_t *rb);
size_t ring_buf_write(ring_buf_t *rb, const uint8_t *data, size_t len);
size_t ring_buf_read(ring_buf_t *rb, uint8_t *buf, size_t len);
void ring_buf_reset(ring_buf_t *rb);
void ring_buf_free(ring_buf_t *rb);
