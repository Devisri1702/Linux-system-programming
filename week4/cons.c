#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>
#include"shared.h"
int main()
{
	int fd;
	struct shared_data *shm;
	fd=shm_open(SHM_NAME,O_RDWR,0666);
	if(fd==-1)
	{
          perror("shm_open");
	  return 1;

	}
	shm=mmap(NULL,sizeof(struct shared_data),PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);

	sem_t *empty=sem_open(SEM_EMPTY,0);
	sem_t *full=sem_open(SEM_FULL,0);

      if (empty == SEM_FAILED || full == SEM_FAILED)
{
    perror("sem_open");
    munmap(shm, sizeof(struct shared_data));
    close(fd);
    return 1;
}
	for(int i=0;i<20;i++)
	{
		sem_wait(full);
		struct packet v;
		
		v=shm->buf[shm->tail];
		shm->tail=(shm->tail+1)%N;
		sem_post(empty);
		 printf("\nReceived packet:\n");
        printf("Sensor ID: %d\n", v.sen_id);
        printf("Sequence: %d\n", v.seq);
		sleep(1);
	}
	sem_close(empty);//closes handles
        sem_close(full);
	munmap(shm,sizeof(struct shared_data));//removes shared memory mapping frm its address space
	close(fd);//close the shared mem descriptor
	shm_unlink(SHM_NAME);
        sem_unlink(SEM_EMPTY);
        sem_unlink(SEM_FULL);

}
