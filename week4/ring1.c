#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
#define N 8
int buf[N];
int in;
int out;
sem_t empty,full;
void* producer(void *arg){
	for(int i=0;i<=19;i++)
	{
		sem_wait(&empty);//atomic compare and xchg
		buf[in]=i;
		in=(in+1)%N;
		printf("Produced i=%d\n",i);
		sem_post(&full);

	}

		return NULL;

}
void* consumer(void *arg){
	int value;
	for(int i=0;i<=19;i++)
	{
		sem_wait(&full);//atomic compare and xchg
		value=buf[out];
		out=(out+1)%N;
		printf("Consumed val=%d\n",value);
		sem_post(&empty);

	}

		return NULL;

}
int main(){
	pthread_t prod,cons;
	sem_init(&empty,0,N);
	sem_init(&full,0,0);
	pthread_create(&prod,NULL,producer,NULL);
	pthread_create(&cons,NULL,consumer,NULL);
	pthread_join(prod,NULL);
	pthread_join(cons,NULL);
	sem_destroy(&empty);
	sem_destroy(&full);
	return 0;







}
