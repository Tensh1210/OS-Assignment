/*
 Author: Nguyen Tuan Hiep
 Last update: 2025-04-24
 */
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int empty(struct queue_t * q) {
        if (q == NULL) return 1;
	return (q->size == 0);
}

void enqueue(struct queue_t * q, struct pcb_t * proc) {
        /* TODO: put a new process to queue [q] */
        if(q->size < MAX_QUEUE_SIZE && proc != NULL) {
                q->proc[q->size] = proc;
                q->size++;
                return;
        }
}

struct pcb_t * dequeue(struct queue_t * q) {
        /* TODO: return a pcb whose prioprity is the highest
         * in the queue [q] and remember to remove it from q
         * */
        if(q->size > 0){
                struct pcb_t * temp = q->proc[0];
                for(int i = 0; i < q->size - 1; i++){
                        q->proc[i] = q->proc[i+1];
                }

                q->proc[q->size - 1] = NULL;
                q->size--;

                return temp;
        }

	return NULL;
}

