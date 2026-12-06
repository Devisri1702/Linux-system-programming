#include<stdio.h>
#include<fcntl.h>
#include<sys/mman.h>
#include<sys/stat.h>
#include<unistd.h>
int main(){
	int fd;
fd=shm_open("/telemetry",O_RDONLY,0600);//file created in /dev/shm/telemetry with no datablocks in harddisk
if(fd==-1)
{
	perror("shm_open");
	return 0;
}
struct stat sb;
fstat(fd,&sb);
if (sb.st_size == 0)
{
printf("The creator has not created the size\n");
return 1;

}
int *p=mmap(NULL,sb.st_size,PROT_READ,MAP_SHARED,fd,0);
if (p == MAP_FAILED) { perror("mmap"); return 1; }
close(fd);
printf("%d\n",*p);
munmap(p,sb.st_size);

return 0;
}
