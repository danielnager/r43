#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

//typedef uint64_t uintb_t;
typedef uint32_t uintb_t;

#define rot(d,v) {v=v<<d|v>>(sizeof(uintb_t)*8-d);}

uintb_t a=0,b=0,c=0,t=0;

inline uintb_t next_random(void)
{

	a+=b;b-=c;
	c^=a;a-=t++;
	rot(11,c);

	return a;
}

#ifdef _USE_MAIN_

#define M 1024

int main(int argc,char**argv)
{
	uintb_t r[M];
	int i;

	while(1){
		for(i=0;i<M;i++)
			r[i]=next_random();
		fwrite(r,i,sizeof(uintb_t),stdout);
	}
	return 0;
}

#endif


#ifdef _BENCHMARK_
volatile uintb_t r;

#if defined(__x86_64__) || defined(_M_X64) || defined(__i386__)
    // Arquitectura x86 / x86_64
    #include <x86intrin.h>
    #define cycle_count() __rdtsc()

#elif defined(__aarch64__)
    // Arquitectura ARM 64-bit (AArch64)
    #define cycle_count() ({ \
        uint64_t _tsc; \
        asm volatile("mrs %0, cntvct_el0" : "=r" (_tsc)); \
        _tsc; \
    })

#else
    #error "Arquitectura no suportada"
#endif

int main(int argc,char**argv)
{
	long bt=0;
	uint64_t t=cycle_count(),c=clock();

	bt=(1L<<32)/sizeof(uintb_t);
	while((bt--)>0)
		r=next_random();

	printf("%f cpb. %f sec.\n",
		(cycle_count()-t)/(double)(1L<<32),
		(clock()-c)/(double)CLOCKS_PER_SEC);

	return 0;
}

#endif
