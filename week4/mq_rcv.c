#include<stdio.h>
#include<string.h>
#include<fcntl.h>
#include<sys/stat.h>
#include<mqueue.h>
#include"mq_header.h"
int main()
{
//mq_unlink(MQ_NAME);
struct mq_attr attr;//holds the settings of a queue
memset(&attr,0,sizeof(attr));
attr.mq_maxmsg=MQ_MAXMSG;
attr.mq_msgsize=sizeof(struct packet);//kernel allocate memory fr a queue based on these 2..like maxsize*msgs
mqd_t mq;
mq=mq_open(MQ_NAME,O_RDONLY,0600,&attr);
struct packet p;
memset(&p,0,sizeof(struct packet));
//p.sen_id=1;
//p.seq=40;
mq_receive(mq,(char *)&p,sizeof(struct packet),0);
printf("%d\n",p.sen_id);
printf("Packet received successfully\n");






































return 0;
}
