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
{       shm_unlink(SHM_NAME);
	sem_unlink(SEM_EMPTY);
	sem_unlink(SEM_FULL);
	int fd;
	struct shared_data *shm;
	fd=shm_open(SHM_NAME,O_CREAT|O_RDWR,0666);//shm size 0 here
	if(fd==-1)
	{
          perror("shm_open");
	  return 1;

	}
	if(ftruncate(fd,sizeof(struct shared_data))==-1)//size increased to size of shared_data
	{
		perror("ftrunctae");
		return 1;


	}
	shm=mmap(NULL,sizeof(struct shared_data),PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
	shm->head=0;
	shm->tail=0;

	sem_t *empty=sem_open(SEM_EMPTY,O_CREAT,0666,N);
	sem_t *full=sem_open(SEM_FULL,O_CREAT,0666,0);


	for(int i=0;i<20;i++)
	{
		sem_wait(empty);
		struct packet v;
		v.sen_id=1;
		v.seq=i+1;
		v.value=(double)(rand()%100);
		
		shm->buf[shm->head]=v;
		shm->head=(shm->head+1)%N;
		sem_post(full);
		printf("Produced packet: %d\n",v.seq);
	sleep(1);
	}
	sem_close(empty);//closes handles
        sem_close(full);
	munmap(shm,sizeof(struct shared_data));//removes shared memory mapping frm its address space
	close(fd);//close the shared mem descriptor
}
