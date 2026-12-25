// Exhaustive decision: can k offsets D (subset of [0,N]) cover [0,N] by
// D + {0,1,4,9,...}? Branch on smallest uncovered u: some d in
// H_u={u-j^2} must be chosen. Pruning (all elementary-rigorous):
//  - top-r gains bound: r remaining offsets cover at most the sum of the
//    r largest gains on the uncovered set;
//  - packing bound: uncovered targets with pairwise-disjoint H_u each
//    need a distinct future offset (greedy maximal packing);
//  - dominance: a candidate whose uncovered-cover is contained in
//    another candidate's is never needed;
//  - memoisation of states proved impossible.
#include <bits/stdc++.h>
using namespace std;
int N,K; const int W=4; // N<=255
using Bits=array<unsigned long long,4>;
vector<Bits> cover;
long long nodes=0;
struct Key{uint64_t w[4];uint8_t rem;bool operator==(const Key&o)const{return rem==o.rem&&!memcmp(w,o.w,32);}};
struct KeyHash{size_t operator()(Key const&k)const noexcept{size_t h=k.rem+0x9e3779b97f4a7c15ULL;
  for(int i=0;i<4;i++){h^=k.w[i]+0x9e3779b97f4a7c15ULL+(h<<6)+(h>>2);}return h;}};
unordered_set<Key,KeyHash> memo;
vector<int> chosen,solution;
int qval[145]={1,1,2,2,2,3,3,4,4,4,4,4,5,5,5,6,6,6,6,6,6,7,7,7,7,7,8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,10,10,10,10,10,10,11,11,11,11,11,11,11,11,11,12,12,12,12,12,12,13,13,13,13,13,13,13,13,13,14,14,14,14,14,14,14,14,15,15,15,15,15,15,15,15,15,15,15,15,16,16,16,16,16,16,16,16,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,18,18,18,18,18,18,18,18,19,19,19,19,19,19,19,19,19,19,19,19,19,20,20,20,20,20,20,20,20,20,20};
int popcnt(const Bits&a){int s=0;for(auto x:a)s+=__builtin_popcountll(x);return s;}
bool dfs(Bits unc,int rem){
  nodes++;
  int left=popcnt(unc);
  if(left==0){solution=chosen;return true;}
  if(rem==0)return false;
  // gains + top-rem bound
  int gains[256];
  for(int d=0;d<=N;d++){int g=0;for(int w=0;w<W;w++)g+=__builtin_popcountll(unc[w]&cover[d][w]);gains[d]=g;}
  int top[256]; memcpy(top,gains,sizeof(int)*(N+1));
  nth_element(top,top+rem,top+N+1,greater<int>());
  long long sum=0; for(int i=0;i<rem;i++)sum+=top[i];
  if(left>sum)return false;
  // packing bound
  {
    bool used[256]={}; int pack=0;
    int us[256],nu=0;
    for(int u=0;u<=N;u++)if(unc[u/64]>>(u%64)&1)us[nu++]=u;
    sort(us,us+nu,[](int a,int b){return (int)sqrt(a)<(int)sqrt(b);});
    for(int i=0;i<nu;i++){int u=us[i];bool ok=true;
      for(int j=0;j*j<=u;j++)if(used[u-j*j]){ok=false;break;}
      if(ok){pack++;for(int j=0;j*j<=u;j++)used[u-j*j]=true;if(pack>rem)return false;}}
  }
  // subinterval bound: chosen+future must cover [0,M] for each M<=144,
  // and offsets >M cover nothing in [0,M]; qval[M] is the exact q(M)
  // (prior table to 100; boundaries 114/122/135 proved by this program).
  if(N>144){
    int cnt_le[145]={};
    for(int d:chosen) if(d<=144) cnt_le[d]++;
    int run=0;
    for(int M=0;M<=144;M++){run+=cnt_le[M]; if(qval[M]-run>rem) return false;}
  }
  Key key; memcpy(key.w,unc.data(),32); key.rem=(uint8_t)rem;
  if(memo.count(key))return false;
  int u=0; while(!(unc[u/64]>>(u%64)&1))u++;
  int cand[32],nc=0;
  for(int j=0;j*j<=u;j++)cand[nc++]=u-j*j;
  int cand2[32],nc2=0;
  for(int i=0;i<nc;i++){int d=cand[i];bool dom=false;
    for(int j2=0;j2<nc;j2++){int e=cand[j2];if(e==d)continue;bool sub=true;
      for(int w=0;w<W;w++)if((unc[w]&cover[d][w])&~(unc[w]&cover[e][w])){sub=false;break;}
      if(sub){dom=true;break;}}
    if(!dom)cand2[nc2++]=d;}
  sort(cand2,cand2+nc2,[&](int a,int b){return gains[a]>gains[b];});
  for(int i=0;i<nc2;i++){int d=cand2[i];
    Bits nxt=unc; for(int w=0;w<W;w++)nxt[w]&=~cover[d][w];
    chosen.push_back(d);
    if(dfs(nxt,rem-1))return true;
    chosen.pop_back();
  }
  memo.insert(key);
  return false;
}
int main(int argc,char**argv){
  N=atoi(argv[1]);K=atoi(argv[2]);
  cover.assign(N+1,Bits{0,0,0,0});
  for(int d=0;d<=N;d++)for(int j=0;d+j*j<=N;j++){int u=d+j*j;cover[d][u/64]|=1ULL<<(u%64);}
  Bits unc{~0ULL,~0ULL,~0ULL,~0ULL};
  for(int u=N+1;u<256;u++)unc[u/64]&=~(1ULL<<(u%64));
  auto t0=chrono::steady_clock::now();
  bool ok=dfs(unc,K);
  double s=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
  cout<<"N="<<N<<" K="<<K<<" feasible="<<ok<<" nodes="<<nodes<<" memo="<<memo.size()<<" sec="<<s;
  if(ok){cout<<" sol=";for(int d:solution)cout<<d<<",";}
  cout<<"\n"; return ok?0:2;
}
