#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef struct { int64_t s; uint32_t code; uint8_t sup; } Ent;
int cmp(const void*x,const void*y){int64_t a=((Ent*)x)->s,b=((Ent*)y)->s; return (a>b)-(a<b);}
int lpf(int a){int m=1;for(int d=2;d*d<=a;d++){while(a%d==0){m=d;a/=d;}}return a>m?a:m;}
long long llgcd(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}

static Ent *gen_d; static long long gen_idx; static int *gen_core; static long long gen_L; static int gen_m,gen_c0;
static void gen_rec(int pos,long long sum,int sup,uint32_t code,uint32_t pow3){
 if(pos==gen_m){gen_d[gen_idx++]=(Ent){sum,code,(uint8_t)sup};return;}
 long long c=gen_L/gen_core[gen_c0+pos];
 gen_rec(pos+1,sum-c,sup+1,code,pow3*3);
 gen_rec(pos+1,sum,sup,code+pow3,pow3*3);
 gen_rec(pos+1,sum+c,sup+1,code+2*pow3,pow3*3);
}
static void radix_sort(Ent*d,long long n){
 Ent*buf=malloc(n*sizeof(Ent)); static long long cnt[65536];
 for(int pass=0;pass<4;pass++){
   memset(cnt,0,sizeof(cnt));
   for(long long i=0;i<n;i++){uint64_t k=((uint64_t)d[i].s)^0x8000000000000000ULL;cnt[(k>>(16*pass))&65535]++;}
   long long sum=0; for(int i=0;i<65536;i++){long long t=cnt[i];cnt[i]=sum;sum+=t;}
   for(long long i=0;i<n;i++){uint64_t k=((uint64_t)d[i].s)^0x8000000000000000ULL;buf[cnt[(k>>(16*pass))&65535]++]=d[i];}
   memcpy(d,buf,n*sizeof(Ent));
 }
 free(buf);
}
int main(int argc,char**argv){
 int thresh=argc>1?atoi(argv[1]):13;
 int A[512],n=0,x; while(scanf("%d",&x)==1)A[n++]=x;
 int core[512],nc=0; int gp[512],ga[512],ng=0;
 for(int i=0;i<n;i++){int p=lpf(A[i]); if(p<=thresh)core[nc++]=A[i]; else{gp[ng]=p;ga[ng]=A[i];ng++;}}
 // group distinct primes
 int primes[128],np=0; for(int i=0;i<ng;i++){int f=0;for(int j=0;j<np;j++)if(primes[j]==gp[i])f=1; if(!f)primes[np++]=gp[i];}
 // sort primes
 for(int i=0;i<np;i++)for(int j=i+1;j<np;j++)if(primes[j]<primes[i]){int t=primes[i];primes[i]=primes[j];primes[j]=t;}
 // L lcm core
 long long L=1; for(int i=0;i<nc;i++){L=L/llgcd(L,core[i])*core[i]; if(L>1000000000000000000LL){fprintf(stderr,"L too big %lld\n",L);return 2;}}
 int h=nc/2;
 Ent *d[2]; long long sz[2];
 for(int part=0;part<2;part++){
   int c0=part?h:0, c1=part?nc:h, m=c1-c0;
   long long total=1; for(int i=0;i<m;i++)total*=3;
   sz[part]=total; d[part]=malloc(total*sizeof(Ent));
   gen_d=d[part];gen_idx=0;gen_core=core;gen_L=L;gen_m=m;gen_c0=c0;
   gen_rec(0,0,0,0,1);
   radix_sort(d[part],total);
 }
 // group options: for each prime, list of (code over its elements, contrib numerator over denom Dg=lcm of a in group? use fraction num/den reduced)
 typedef struct{int code;int sup;long long num,den;} Opt;
 Opt *opts[128]; int nopts[128]; int gidx[128][16]; int gsz[128];
 for(int pi=0;pi<np;pi++){
   int p=primes[pi],m=0; for(int i=0;i<ng;i++)if(gp[i]==p)gidx[pi][m++]=ga[i]; gsz[pi]=m;
   long long total=1;for(int i=0;i<m;i++)total*=3;
   opts[pi]=malloc(total*sizeof(Opt)); int cnt=0;
   for(long long code=0;code<total;code++){
     long long t=code; int e[16],sup=0;
     for(int i=0;i<m;i++){e[i]=(int)(t%3)-1;t/=3; if(e[i])sup++;}
     // Sp=sum e/(a/p), denominator lcm of ms
     long long Dm=1; for(int i=0;i<m;i++){int mm=gidx[pi][i]/p; Dm=Dm/llgcd(Dm,mm)*mm;}
     long long Spn=0; for(int i=0;i<m;i++)Spn+=e[i]*(Dm/(gidx[pi][i]/p));
     if(!(Spn==0 || Spn%p==0)) continue;
     long long Dg=1; for(int i=0;i<m;i++)Dg=Dg/llgcd(Dg,gidx[pi][i])*gidx[pi][i];
     long long num=0; for(int i=0;i<m;i++)num+=e[i]*(Dg/gidx[pi][i]);
     long long g=llgcd(llabs(num),Dg); if(g>1){num/=g;Dg/=g;}
     opts[pi][cnt++]=(Opt){(int)code,sup,num,Dg};
   }
   nopts[pi]=cnt;
 }
 long long combos=1; for(int i=0;i<np;i++)combos*=nopts[i];
 fprintf(stderr,"n=%d core=%d groups=%d combos=%lld L=%lld sizes=%lld,%lld\n",n,nc,np,combos,L,sz[0],sz[1]);
 int bestSup=1000; static int collA[3000][20]; static int collN[3000]; int ncoll=0; int bestRelA[512],bestRelE[512],bestRelN=0;
 // iterate combos odometer
 int idx[128]={0};
 for(long long combo=0;combo<combos;combo++){
   // contrib fraction sum
   long long num=0,den=1; int gsup=0;
   for(int pi=0;pi<np;pi++){Opt*o=&opts[pi][idx[pi]]; gsup+=o->sup;
     long long nd=den/llgcd(den,o->den)*o->den; num=num*(nd/den)+o->num*(nd/o->den); den=nd;
     long long g=llgcd(llabs(num),den); if(g>1){num/=g;den/=g;}}
   if(gsup<bestSup){
     // need core scaled sum = -L*num/den integer
     __int128 need128=-( (__int128)L*num);
     if(need128%den==0){
       long long need=(long long)(need128/den);
       // two pointer: d0 ascending, d1 descending
       long long i=0,j=sz[1]-1;
       while(i<sz[0]&&j>=0){
         long long s=(long long)d[0][i].s+d[1][j].s;
         if(s<need)i++; else if(s>need)j--;
         else{
           // collect equal ranges, find min support pair (excluding all zero)
           long long i2=i; while(i2<sz[0]&&d[0][i2].s==d[0][i].s)i2++;
           long long j2=j; while(j2>=0&&d[1][j2].s==d[1][j].s)j2--;
           for(long long ii=i;ii<i2;ii++)for(long long jj=j2+1;jj<=j;jj++){
             int tot=gsup+d[0][ii].sup+d[1][jj].sup;
             if(tot>0&&tot<=10&&ncoll<3000){
               int tmpA[20],tmpN=0; uint32_t cd=d[0][ii].code; for(int k=0;k<h;k++){int e=cd%3-1;cd/=3; if(e)tmpA[tmpN++]=core[k];}
               cd=d[1][jj].code; for(int k=h;k<nc;k++){int e=cd%3-1;cd/=3; if(e)tmpA[tmpN++]=core[k];}
               for(int pi2=0;pi2<np;pi2++){int cd2=opts[pi2][idx[pi2]].code; for(int k=0;k<gsz[pi2];k++){int e=cd2%3-1;cd2/=3; if(e)tmpA[tmpN++]=gidx[pi2][k];}}
               for(int a1=0;a1<tmpN;a1++)for(int b1=a1+1;b1<tmpN;b1++)if(tmpA[b1]<tmpA[a1]){int tt=tmpA[a1];tmpA[a1]=tmpA[b1];tmpA[b1]=tt;}
               int dup=0; for(int c1=0;c1<ncoll;c1++){if(collN[c1]==tmpN&&!memcmp(collA[c1],tmpA,tmpN*sizeof(int))){dup=1;break;}}
               if(!dup){memcpy(collA[ncoll],tmpA,tmpN*sizeof(int));collN[ncoll++]=tmpN;}
             }
             if(tot>0&&tot<bestSup){
               bestSup=tot; bestRelN=0;
               uint32_t code=d[0][ii].code; for(int k=0;k<h;k++){int e=code%3-1;code/=3; if(e){bestRelA[bestRelN]=core[k];bestRelE[bestRelN++]=e;}}
               code=d[1][jj].code; for(int k=h;k<nc;k++){int e=code%3-1;code/=3; if(e){bestRelA[bestRelN]=core[k];bestRelE[bestRelN++]=e;}}
               for(int pi=0;pi<np;pi++){int code2=opts[pi][idx[pi]].code; for(int k=0;k<gsz[pi];k++){int e=code2%3-1;code2/=3; if(e){bestRelA[bestRelN]=gidx[pi][k];bestRelE[bestRelN++]=e;}}}
             }
           }
           i=i2; j=j2;
         }
       }
     }
   }
   // increment
   for(int pi=0;pi<np;pi++){idx[pi]++; if(idx[pi]<nopts[pi])break; idx[pi]=0;}
 }
 if(bestSup==1000){printf("NONE\n");}
 else{printf("REL %d",bestSup); for(int i=0;i<bestRelN;i++)printf(" %d:%d",bestRelA[i],bestRelE[i]); printf("\n");
   for(int c1=0;c1<ncoll;c1++){printf("CUT"); for(int i=0;i<collN[c1];i++)printf(" %d",collA[c1][i]); printf("\n");}}
 return 0;
}
