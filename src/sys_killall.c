/*
 * Copyright (C) 2025 pdnguyen of HCMC University of Technology VNU-HCM
 */

/* Sierra release
 * Source Code License Grant: The authors hereby grant to Licensee
 * personal permission to use and modify the Licensed Source Code
 * for the sole purpose of studying while attending the course CO2018.
 */

 /*
 Author: Dang Gia Hung
 Last update: 2025-04-24
 Description: syscall killall
 */

// Include lib header files (myself)*/
/* -------------------------------------- */
#include "queue.h"
#include "sched.h"
#include <string.h>
/* -------------------------------------- */
#include "common.h"
#include "syscall.h"
#include "stdio.h"
#include "libmem.h"

int __sys_killall(struct pcb_t *caller, struct sc_regs* regs)
{
    char proc_name[100];
    uint32_t data;

    //hardcode for demo only
    uint32_t memrg = regs->a1;
    
    /* TODO: Get name of the target proc */
    //proc_name = libread..
    int i = 0;
    data = 0;
    while(data != -1){
        libread(caller, memrg, i, &data);
        proc_name[i]= data;
        if(data == -1) proc_name[i]='\0';
        i++;
    }
    printf("The procname retrieved from memregionid %d is \"%s\"\n", memrg, proc_name);
    /* Idea for implementation:
     * 1. Get the name of the process to be terminated
     * 2. Traverse the running_list and mlq_ready_queue to find the process
     * 3. If found, free the process and remove it from the list caller and list of kernel
     * 4. If not found, increment the index and continue searching
     * 5. If the process is not found in both lists, return -1
     * NOTE: I have implemented the help function free_proc() to free the process in sched.c
     */


    /* TODO: Traverse proclist to terminate the proc
     *       strcmp to check the process match proc_name
     */
    struct queue_t *lst_rmv = malloc(sizeof(struct queue_t));
    //caller->running_list
    for (int i =0; i <caller->running_list->size;) {
        struct pcb_t *curr_proc =caller->running_list->proc[i];
        dequeue(caller->running_list);
        
        /* ----------------------------------------------------- */
        /* Get name of the current process 
         Get process name from path
         */
        char *curr_proc_name =strrchr(curr_proc->path, '/');
        if (curr_proc_name) ++curr_proc_name;

        /*DEBUG current process in list*/
        //printf("Current process in running_list: %s\n", curr_proc_name);  //Name curr_proc
        /* ----------------------------------------------------- */
        if (strcmp(curr_proc_name, proc_name) ==0) {
            free_proc(curr_proc);
            enqueue(lst_rmv, curr_proc);
        }
        else {
            enqueue(caller->running_list, curr_proc);
            ++i; //Increment only if no process is terminated
        }
    }

    //caller->mlq_ready_queue
#ifdef MLQ_SCHED
    for (int i =0; i <MAX_PRIO; ++i) {
        if (!empty(&caller->mlq_ready_queue[i])) {
            for (int j =0; j <caller->mlq_ready_queue[i].size; ++j) {
                struct pcb_t *curr_proc = caller->mlq_ready_queue[i].proc[j];
                dequeue(&caller->mlq_ready_queue[i]);
                char *curr_proc_name =strrchr(curr_proc->path, '/');
                if (curr_proc_name) ++curr_proc_name;
                /* [DEBUG] current process in list*/
                //printf("Current process mlq_ready_queue: %s\n", curr_proc_name);  //Name curr_proc
                if (strcmp(curr_proc_name, proc_name) ==0) {
                    free_proc(curr_proc);
                    enqueue(lst_rmv, curr_proc);
                }
                else {
                    enqueue(&caller->mlq_ready_queue[i], curr_proc);
                    ++j; //Increment only if no process is terminated
                }
            }
        }
    }
#endif
    /* TODO Maching and terminating 
     *       all processes with given
     *        name in var proc_name
     */
    if (empty(lst_rmv)) {
        free(lst_rmv);
        return -1;
    }
    free(lst_rmv);

    return 0; 
}
