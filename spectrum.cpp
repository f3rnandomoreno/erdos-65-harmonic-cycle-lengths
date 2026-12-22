// Reads graph6 lines on stdin (n <= 16). Argument: d. For each graph, computes the exact set of cycle lengths by dynamic
// programming over vertex subsets and compares s(G) with B_d = sum_{j=2}^d 1/(2j) in integers (common denominator lcm(1..16)).
// Output: number of graphs, number with s(G) < B_d ("violan"), min s(G) - B_d ("=" if it is exactly 0), how many attain the
// minimum, one graph attaining it, and how many graphs lack both {4..d+2} and the even lengths {4..2d+2}.
// It also reports how many graphs have s(G) = B_d without being K_{d,n-d}; exit status 1 if any graph is below B_d or
// such a graph exists, 0 otherwise.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <iostream>
using namespace std; typedef long long ll;
int main(int c,char**v){ int d=atoi(v[1]); ll D=1; auto g=[](ll a,ll b){while(b){ll t=a%b;a=b;b=t;}return a;}; for(int i=2;i<=16;i++) D=D/g(D,i)*i;
 ll Bd=0; for(int j=2;j<=d;j++) Bd+=D/(2*j); string s; ll tot=0,mn=1e18,cnt=0,viol=0,falta=0,eqnotK=0; string w; vector<unsigned> R;
 while(getline(cin,s)){ int n=s[0]-63; unsigned a[16]={0}; int k=0; for(int j=1;j<n;j++) for(int i=0;i<j;i++,k++) if((s[1+k/6]-63)>>(5-k%6)&1) a[i]|=1u<<j,a[j]|=1u<<i;
  unsigned L=0; // R[mask] = endpoints of paths that start at the least vertex of mask and visit all of mask
  R.assign(1u<<n,0); for(int i=0;i<n;i++) R[1u<<i]=1u<<i;
  for(unsigned m=1;m<(1u<<n);m++){ unsigned e=R[m]; if(!e) continue; int lo=__builtin_ctz(m); int p=__builtin_popcount(m); if(p>=3&&(e&a[lo])) L|=1u<<p; unsigned hi=~((2u<<lo)-1)&((1u<<n)-1)&~m;
   for(unsigned x=e;x;x&=x-1){ unsigned q=a[__builtin_ctz(x)]&hi; for(;q;q&=q-1) R[m|(q&-q)]|=q&-q; } }
  ll t=0; for(int l=3;l<=n;l++) if(L>>l&1) t+=D/l; tot++; if(t<Bd) viol++;
  if(t==Bd){ // is G = K_{d,n-d}? its complement must be two disjoint cliques of sizes d and n-d
   unsigned full=(1u<<n)-1; bool isK=true; int sizes[2]={0,0},nc=0; unsigned seen=0;
   for(int x=0;x<n&&isK;x++){ unsigned c=~a[x]&full; for(unsigned y=c;y;y&=y-1) if((~a[__builtin_ctz(y)]&full)!=c) isK=false;
    if(!(seen>>x&1)){ if(nc<2) sizes[nc]=__builtin_popcount(c); nc++; seen|=c; } }
   if(nc!=2) isK=false; if(isK && !((sizes[0]==d&&sizes[1]==n-d)||(sizes[1]==d&&sizes[0]==n-d))) isK=false;
   if(!isK) eqnotK++; } if(t<mn) mn=t,cnt=0,w=s; if(t==mn) cnt++;
  bool ev=true,co=true; for(int j=2;j<=d+1;j++) if(!(L>>(2*j)&1)) ev=false; for(int l=4;l<=d+2;l++) if(!(L>>l&1)) co=false; if(!ev&&!co) falta++; }
 printf("d=%d graphs=%lld below=%lld min-B_d=%.6f%s attaining=%lld witness=%s lacking{4..d+2}and{even 4..2d+2}=%lld equal_not_K=%lld\n",d,tot,viol,tot?double(mn-Bd)/D:0,tot&&mn==Bd?"(exactly)":"",cnt,w.c_str(),falta,eqnotK);
 return (viol||eqnotK)?1:0; }
