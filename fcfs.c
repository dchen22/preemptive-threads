/*
 * fcfs.c
 *
 * Implementation of a first-come first-served scheduler.
 * Becomes round-robin once preemption is enabled.
 */

#include "ut369.h"
#include "queue.h"
#include "thread.h"
#include "schedule.h"
#include <stdlib.h>
#include <assert.h>

static fifo_queue_t *ready_queue = NULL;

int 
fcfs_init(void)
{
    ready_queue = queue_create(THREAD_MAX_THREADS);
    if (ready_queue == NULL)
    {
        return THREAD_NOMEMORY;
    }
    return 0;
}

int
fcfs_enqueue(struct thread * thread)
{
    int ret = queue_push(ready_queue, thread);
    if (ret != 0)
    {
        return THREAD_NOMORE;
    }
    return 0;
}

struct thread *
fcfs_dequeue(void)
{
    return queue_pop(ready_queue);
}

struct thread *
fcfs_remove(Tid tid)
{
    return queue_remove(ready_queue, tid);
}

void
fcfs_destroy(void)
{
    queue_destroy(ready_queue);
    ready_queue = NULL;
}