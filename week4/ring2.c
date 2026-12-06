#include<stdio.h>
#include<pthread.h>
#include<semaphore.h>
#include<unistd.h>
#define N 8
int buf[N];
int in;
int out;
sem_t empty,full;
pthread_mutex_t inlock,outlock;
void* producer(void *arg){
	int v=*(int *)arg;
	for(int i=(v*100);i<=v*100+19;i++)
	{
		
		
		sem_wait(&empty);//atomic compare and xchg
		//usleep(10000);
		pthread_mutex_lock(&outlock);
		buf[in]=i;

		in=(in+1)%N;
		pthread_mutex_unlock(&outlock);
		printf("Produced i=%d\n",i);
		sem_post(&full);

	}

		return NULL;

}
void* consumer(void *arg){
	int value;
	for(int i=0;i<=19;i++)
	{      // usleep(10000);
		sem_wait(&full);//atomic compare and xchg
		pthread_mutex_lock(&inlock);
		value=buf[out];
		out=(out+1)%N;
		pthread_mutex_unlock(&inlock);
		printf("Consumed val=%d\n",value);
		sem_post(&empty);

	}

		return NULL;

}
int main(){
	int id[2]={0,1};
	pthread_mutex_init(&inlock,NULL);
	pthread_mutex_init(&outlock,NULL);

	pthread_t prod[2],cons[2];
	sem_init(&empty,0,N);
	sem_init(&full,0,0);
	pthread_create(&prod[0],NULL,producer,&id[0]);
	pthread_create(&prod[1],NULL,producer,&id[1]);

	pthread_create(&cons[0],NULL,consumer,&id[0]);
	pthread_create(&cons[1],NULL,consumer,&id[1]);
	pthread_join(prod[0],NULL);
	pthread_join(prod[1],NULL);
	pthread_join(cons[0],NULL);
	pthread_join(cons[1],NULL);
	sem_destroy(&empty);
	sem_destroy(&full);
	pthread_mutex_destroy(&inlock);
	pthread_mutex_destroy(&outlock);
	return 0;







}
