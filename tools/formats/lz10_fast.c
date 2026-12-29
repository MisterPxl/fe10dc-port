/* The mod builder's slow loops in C (docs/port/RELEASE.md): one library, loaded by lz10.py. Every
   function gives the same bytes as the Python code it stands for; without the library that code runs.
   lz10 / lz10c: packing; fe10_solve, fe10_blur, fe10_level: font_trace.py; mathfast.c: the battle models. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* returns the decompressed size or -1 */
long lz10(const unsigned char* d, size_t n, unsigned char* out, size_t cap){
  if(n<4||d[0]!=0x10) return -1;
  size_t size=d[1]|d[2]<<8|(size_t)d[3]<<16, pos=4, o=0;
  if(size==0){ if(n<8) return -1; size=d[4]|d[5]<<8|(size_t)d[6]<<16|(size_t)d[7]<<24; pos=8; }
  if(size>cap) return -2;
  while(o<size){ if(pos>=n) return -1;
    unsigned f=d[pos++];
    for(int b=0;b<8&&o<size;b++){
      if(f&(0x80>>b)){ if(pos+1>=n) return -1;
        unsigned b0=d[pos], b1=d[pos+1]; pos+=2;
        size_t len=(b0>>4)+3, dist=((b0&15)<<8|b1)+1; if(dist>o) return -1;
        for(size_t i=0;i<len&&o<size;i++){ out[o]=out[o-dist]; o++; }
      } else { if(pos>=n) return -1; out[o++]=d[pos++]; } } }
  return (long)size; }

/* refined_props.lz10_compress: the longest match among the last `chain` places within 4096 bytes
   that begin with the same three bytes, the nearest of equal ones. out: n + n/8 + 16 bytes. Returns
   the packed size (a multiple of 4), -1 without memory */
long lz10c(const unsigned char* d, size_t n, unsigned char* out, int chain){
  enum { HB=16 };
  size_t o=0, i=0;
  int32_t *head=malloc(sizeof(int32_t)<<HB), *prev=malloc(sizeof(int32_t)*(n?n:1));
  if(!head||!prev){ free(head); free(prev); return -1; }
  memset(head,0xff,sizeof(int32_t)<<HB);
  out[o++]=0x10; out[o++]=n&255; out[o++]=n>>8&255; out[o++]=n>>16&255;
  #define KEY(p) ((uint32_t)d[p]<<16|(uint32_t)d[(p)+1]<<8|d[(p)+2])
  #define HASH(k) ((k)*2654435761u>>(32-HB))
  while(i<n){
    size_t at=o++; unsigned char f=0;
    for(int b=0;b<8&&i<n;b++){
      size_t bl=0, bd=0;
      if(i+3<=n){
        uint32_t k=KEY(i); size_t mx=n-i<18?n-i:18; int left=chain;
        for(int32_t j=head[HASH(k)];j>=0&&left;j=prev[j]){
          size_t dist=i-(size_t)j, l=3;
          if(dist>4096) break;
          if(KEY(j)!=k) continue;
          left--;
          while(l<mx&&d[j+l]==d[i+l]) l++;
          if(l>bl){ bl=l; bd=dist; if(l==mx) break; } } }
      size_t step=bl>=3?bl:1;
      for(size_t k=i;k<i+step&&k+2<n;k++){ uint32_t h=HASH(KEY(k)); prev[k]=head[h]; head[h]=(int32_t)k; }
      if(bl>=3){ f|=0x80>>b; size_t v=(bl-3)<<12|(bd-1); out[o++]=(unsigned char)(v>>8); out[o++]=v&255; }
      else out[o++]=d[i];
      i+=step; }
    out[at]=f; }
  #undef KEY
  #undef HASH
  while(o%4) out[o++]=0;
  free(head); free(prev);
  return (long)o; }

/* ---- font_trace.py. No fused multiply-add: numpy rounds after the multiplication */
#if defined(__clang__)
#pragma STDC FP_CONTRACT OFF
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif
/* AVX2 where the processor has it: the same additions and products, eight at a time */
#if defined(__x86_64__) && defined(__GNUC__)
#include <cpuid.h>
#define AVX2 __attribute__((target("avx2")))
static int has_avx2(void){
  static int is=-1; unsigned a,b,c,d,lo,hi;
  if(is<0){ int y=0;
    if(__get_cpuid(1,&a,&b,&c,&d)&&(c>>27&1)&&(c>>28&1)){
      __asm__ volatile("xgetbv":"=a"(lo),"=d"(hi):"c"(0));
      if((lo&6)==6&&__get_cpuid_count(7,0,&a,&b,&c,&d)) y=b>>5&1; }
    is=y; }
  return is; }
#define BOTH(name, params, args) \
  AVX2 static void name##_avx2 params { name##_any args; } \
  static void name##_base params { name##_any args; } \
  static void name##_go params { if(has_avx2()) name##_avx2 args; else name##_base args; }
#else
#define BOTH(name, params, args) static void name##_go params { name##_any args; }
#endif
#define INL static inline __attribute__((always_inline)) void

/* o[x] = c[x] * k[r] + sum over i of k[i] * (P(i)[x] + Q(i)[x]); BLK sums at a time stay in registers */
#define BLK 32
#define WSUM(o, c, P, Q, w) do{ long x_=0; \
    for(;x_+BLK<=(w);x_+=BLK){ float t[BLK]; const float* e=(c)+x_; \
      for(int j=0;j<BLK;j++) t[j]=k[r]*e[j]; \
      for(long i=0;i<r;i++){ const float *p=(P)+x_, *q=(Q)+x_; float g=k[i]; \
        for(int j=0;j<BLK;j++){ float u_=p[j]+q[j]; float m_=g*u_; t[j]=t[j]+m_; } } \
      memcpy((o)+x_,t,sizeof t); } \
    for(;x_<(w);x_++){ float t=k[r]*(c)[x_]; \
      for(long i=0;i<r;i++){ float u_=(P)[x_]+(Q)[x_]; float m_=k[i]*u_; t=t+m_; } \
      (o)[x_]=t; } }while(0)
/* a row along itself, its ends repeated; tmp: n + 2r */
INL line_any(const float* b, long n, const float* k, long r, float* tmp, float* o){
  for(long x=0;x<r;x++){ tmp[x]=b[0]; tmp[r+n+x]=b[n-1]; }
  memcpy(tmp+r,b,(size_t)n*sizeof(float));
  WSUM(o,tmp+r,tmp+i,tmp+2*r-i,n); }
/* pictures lie column by column here: a "line" is a column of h values, there are w.
   mid: w * h, tmp: h + 2r */
INL blur_any(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out){
  for(long x=0;x<w;x++) line_any(a+h*x,h,k,r,tmp,mid+h*x);
  #define COL(j) (mid+h*((j)<0?0:(j)>=w?w-1:(j)))
  for(long x=0;x<w;x++) WSUM(out+h*x,COL(x),COL(x-r+i),COL(x+r-i),h);
  #undef COL
}
BOTH(blur,(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out),(a,h,w,k,r,tmp,mid,out))
void fe10_blur(const float* a, long h, long w, const float* k, long r, float* tmp, float* mid, float* out){
  blur_go(a,h,w,k,r,tmp,mid,out); }

/* solve(): all steps but the last. f: the level set, w columns of h = gh * 16; on: gh x gw cells of
   16 x 16; ow: hh x ww cells of 16 rows x 21 columns at (oy, ox), or 0. edge[s], k2 at kat[s], r2[s]:
   what the step s uses; tmp: see font_trace.py */
#define G 16
#define GW 21
/* reduce_to: e[column][row] of the cells of 16 rows x sx columns, u the first one's corner, h apart
   the columns; numpy adds up each row of a cell (eight sums, then the rest) and then the rows. t: a column */
INL cells_any(const float* u, long h, long gh, long gw, long sx, float* t, float* e){
  long n=gh*G;
  for(long c=0;c<gw;c++){ float* o=e+c*gh; const float* p=u+h*c*sx;
    #define P2(j) (p[(j)*h+y]+p[(8+(j))*h+y])
    for(long y=0;y<n;y++) t[y]=((P2(0)+P2(1))+(P2(2)+P2(3)))+((P2(4)+P2(5))+(P2(6)+P2(7)));
    #undef P2
    for(long x=16;x<sx;x++){ const float* q=p+x*h; for(long y=0;y<n;y++) t[y]+=q[y]; }
    for(long y=0;y<gh;y++){ float v=0.0f; for(int j=0;j<G;j++) v+=t[y*G+j]; o[y]=v/(float)(G*sx); } } }
INL dead_any(const float* on, long gh, long gw, float dead, float* e){
  for(long c=0;c<gw;c++) for(long y=0;y<gh;y++){ float d=on[y*gw+c]-e[c*gh+y], q=(d<0?-d:d)-dead;
    q=q>0.0f?q:0.0f; e[c*gh+y]=d<0?-q:q; } }
INL solve_any(float* f, const float* on, long gh, long gw, const float* ow, long hh, long ww, long oy, long ox,
              long steps, const float* edge, const float* gain, float dead, const float* k1, long r1,
              const float* k2s, const long long* kat, const long long* r2s, float* tmp){
  long h=gh*G, w=gw*G;
  float *u=tmp, *E=u+h*w, *F=E+gh*gw, *b=F+hh*ww, *line=b+h, *q=line+h+128, *kinds=q+h, *ring=kinds+(size_t)h*(2*gw+ww+4);
  for(long s=0;s<steps;s++){
    float ed=edge[s], ga=gain[s]; const float* k2=k2s+kat[s]; long r2=(long)r2s[s], keep=2*r2+1;
    for(long i=0;i<h*w;i++){ float t=0.5f+f[i]*16.0f/ed; t=t<0.0f?0.0f:t; u[i]=t>1.0f?1.0f:t; }
    cells_any(u,h,gh,gw,G,b,E); dead_any(on,gh,gw,dead,E);
    if(ow){ cells_any(u+h*ox+oy,h,hh,ww,GW,b,F); dead_any(ow,hh,ww,dead,F); }
    /* the differences pushed back, blurred down the columns: few columns differ from their neighbour */
    short kind[4096]; char any[4096]; long nk=0;
    for(long x=0;x<w;x++){
      long c=x/G, d=ow&&x>=ox&&x<ox+ww*GW?(x-ox)/GW:-1;
      if(x){ long x0=x-1, d0=ow&&x0>=ox&&x0<ox+ww*GW?(x0-ox)/GW:-1;
        if(x0/G==c&&d0==d){ kind[x]=(short)(nk-1); continue; } }
      int a=0;
      for(long y=0;y<gh;y++){ float v=E[c*gh+y]; a|=v!=0.0f; for(int j=0;j<G;j++) b[y*G+j]=v; }
      if(d>=0) for(long y=0;y<hh;y++){ float v=0.8f*F[d*hh+y]; a|=v!=0.0f; for(int j=0;j<G;j++) b[oy+y*G+j]+=v; }
      if(a) line_any(b,h,k1,r1,line,kinds+h*nk);
      any[nk]=(char)a; kind[x]=(short)nk++; }
    for(long i=0;i<h;i++) q[i]=0.0f;
    float* zero=kinds+h*nk; memset(zero,0,(size_t)h*sizeof(float));
    for(long x=0,d=0;d<w;x++){
      if(x<w){
        long lo=x-r1<0?0:x-r1, hi=x+r1>=w?w-1:x+r1; int a=0; float* o=f+h*x;
        for(long j=kind[lo];j<=kind[hi];j++) a|=any[j];
        if(a){
          #define COL(j) (any[kind[(j)<0?0:(j)>=w?w-1:(j)]]?kinds+h*kind[(j)<0?0:(j)>=w?w-1:(j)]:zero)
          { const float* k=k1; long r=r1; WSUM(q,COL(x),COL(x-r+i),COL(x+r-i),h); }
          #undef COL
          for(long y=0;y<h;y++){ float t=o[y]+ga*q[y]; t=t<-1.0f?-1.0f:t; b[y]=t>1.0f?1.0f:t; } }
        else for(long y=0;y<h;y++){ float t=o[y]; t=t<-1.0f?-1.0f:t; b[y]=t>1.0f?1.0f:t; }
        line_any(b,h,k2,r2,line,ring+h*(x%keep)); }
      if(x>=r2){
        #define COL(j) (ring+h*(((j)<0?0:(j)>=w?w-1:(j))%keep))
        const float* k=k2; long r=r2;
        WSUM(f+h*d,COL(d),COL(d-r+i),COL(d+r-i),h);
        #undef COL
        d++; } } } }
BOTH(solve,(float* f, const float* on, long gh, long gw, const float* ow, long hh, long ww, long oy, long ox,
            long steps, const float* edge, const float* gain, float dead, const float* k1, long r1,
            const float* k2s, const long long* kat, const long long* r2s, float* tmp),
     (f,on,gh,gw,ow,hh,ww,oy,ox,steps,edge,gain,dead,k1,r1,k2s,kat,r2s,tmp))
void fe10_solve(float* f, const float* on, long gh, long gw, const float* ow, long hh, long ww, long oy, long ox,
                long steps, const float* edge, const float* gain, float dead, const float* k1, long r1,
                const float* k2s, const long long* kat, const long long* r2s, float* tmp){
  solve_go(f,on,gh,gw,ow,hh,ww,oy,ox,steps,edge,gain,dead,k1,r1,k2s,kat,r2s,tmp); }
/* solve()'s last step: the sum, added as numpy does, of 0.5 + (b - mid) * crisp cut to 0..1 */
static float level(const float* b, long n, float mid, float crisp){
  #define AT(i) (at_=0.5f+(b[i]-mid)*crisp, at_=at_<0.0f?0.0f:at_, at_>1.0f?1.0f:at_)
  float at_;
  if(n<8){ float s=0.0f; for(long i=0;i<n;i++) s+=AT(i); return s; }
  if(n<=128){ float r[8]; long i=8; for(int j=0;j<8;j++) r[j]=AT(j);
    for(;i<n-n%8;i+=8) for(int j=0;j<8;j++) r[j]+=AT(i+j);
    float s=((r[0]+r[1])+(r[2]+r[3]))+((r[4]+r[5])+(r[6]+r[7]));
    for(;i<n;i++) s+=AT(i);
    return s; }
  #undef AT
  long m=n/2; m-=m%8;
  return level(b,m,mid,crisp)+level(b+m,n-m,mid,crisp); }
float fe10_level(const float* b, long n, float mid, float crisp){ return level(b,n,mid,crisp); }
#undef G
#undef GW
#undef AVX2

#include "mathfast.c"   /* the battle models' matrices and animations */
