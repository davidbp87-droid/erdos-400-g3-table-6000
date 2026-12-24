// Exact g_3(n) for n<=N: max excess r=a+b+c-n s.t. a!b!c! | n! (a<=b<=c).
// Legendre digit-sum criterion: r <= s_p(a)+s_p(b)+s_p(c)-s_p(n) for all primes p.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int N,RMAX=40;
static unsigned short *ds; // ds[pidx*(N+RMAX+1)+x]
static int primes[10000],np;
static int *g,*wa,*wb,*wc;
static int digit_sum(int x,int p){int t=0;while(x){t+=x%p;x/=p;}return t;}
int main(int argc,char**argv){
  N=atoi(argv[1]);
  int LIM=N+RMAX;
  char*comp=calloc(LIM+1,1);
  for(int i=2;i<=LIM;i++) if(!comp[i]){primes[np++]=i; if((long long)i*i<=LIM)for(int j=i*i;j<=LIM;j+=i)comp[j]=1;}
  ds=malloc((size_t)np*(LIM+1)*2);
  for(int i=0;i<np;i++)for(int x=0;x<=LIM;x++)ds[(size_t)i*(LIM+1)+x]=digit_sum(x,primes[i]);
  g=calloc(N+1,4); wa=calloc(N+1,4);wb=calloc(N+1,4);wc=calloc(N+1,4);
  long long triples=0,checked=0;
  for(int a=1;a<=N;a++)for(int b=a;b<=N;b++){
    if(a+b+ b>LIM)break;
    for(int c=b;c<=N;c++){
      int S=a+b+c; if(S>LIM)break;
      triples++;
      int rlo=S-N; if(rlo<0)rlo=0;
      int rhi=S-c; if(rhi>RMAX)rhi=RMAX; // n>=c
      // upper bound from p=2,3
      int D2=ds[a]+ds[b]+ds[c];
      int D3=ds[(LIM+1)+a]+ds[(LIM+1)+b]+ds[(LIM+1)+c];
      for(int r=rhi;r>=rlo;r--){
        int n=S-r; if(n<1)continue;
        if(r<=g[n])continue;
        if(r>D2-ds[n])continue;
        if(r>D3-ds[(LIM+1)+n])continue;
        checked++;
        int ok=1;
        for(int i=2;i<np&&primes[i]<=c;i++){
          size_t base=(size_t)i*(LIM+1);
          if(r>ds[base+a]+ds[base+b]+ds[base+c]-ds[base+n]){ok=0;break;}
        }
        if(ok){g[n]=r;wa[n]=a;wb[n]=b;wc[n]=c;}
      }
    }
  }
  printf("N=%d triples=%lld full_checks=%lld\n",N,triples,checked);
  long long sum=0; int best=0;
  for(int n=1;n<=N;n++){sum+=g[n]; if(g[n]>best){best=g[n];
    printf("record g3=%d at n=%d witness %d %d %d\n",best,n,wa[n],wb[n],wc[n]);}}
  printf("sum g3(1..%d)=%lld mean=%.6f max=%d\n",N,sum,(double)sum/N,best);
  FILE*f=fopen(argv[2],"w");
  for(int n=1;n<=N;n++)fprintf(f,"%d %d %d %d %d\n",n,g[n],wa[n],wb[n],wc[n]);
  fclose(f);
  return 0;
}
