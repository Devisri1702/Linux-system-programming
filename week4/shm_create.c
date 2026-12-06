#include<stdio.h>
#include<fcntl.h>
#include<sys/mman.h>
#include<sys/stat.h>
#include<unistd.h>
int main(){
	int fd;
fd=shm_open("/telemetry",O_RDWR|O_CREAT,0600);//file created in /dev/shm/telemetry with no datablocks in harddisk
if(fd==-1)
{
	perror("shm_open");
	return 0;
}
ftruncate(fd,4096);//set the size of the file to 4096 bytes..no mem is allocated at this moment
int *p=mmap(NULL,4096,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
close(fd);
*p=10;
munmap(p,4096);

return 0;
}
