#define SHM_NAME "/telemetry"
#define SEM_EMPTY "/tel_empty"
#define SEM_FULL "/tell_full"
#define N 8
struct packet{
	int sen_id;
	int seq;
	double value;
};
struct shared_data{
	int head;
	int tail;
	struct packet buf[N];
};


