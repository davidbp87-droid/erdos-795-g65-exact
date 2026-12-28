#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){int n=atoi(argv[1]);int K=atoi(argv[2]);
 vector<pair<unsigned long long,unsigned __int128>> v; // product, mask over 2..n (64 bits)
 function<void(int,int,unsigned long long,unsigned __int128)> rec=[&](int start,int depth,unsigned long long p,unsigned __int128 mask){
  if(depth>0) v.emplace_back(p,mask);
  if(depth==K) return;
  for(int i=start;i<=n;i++){ if(p> (unsigned long long)4e18/i) continue; rec(i+1,depth+1,p*i,mask|((unsigned __int128)1<<(i-2))); }
 };
 rec(2,0,1,0);
 sort(v.begin(),v.end());
 vector<unsigned __int128> rels;
 for(size_t i=0;i<v.size();){size_t j=i;while(j<v.size()&&v[j].first==v[i].first)j++;
  for(size_t a=i;a<j;a++)for(size_t b=a+1;b<j;b++) if(!(v[a].second&v[b].second)) rels.push_back(v[a].second|v[b].second);
  i=j;}
 sort(rels.begin(),rels.end()); rels.erase(unique(rels.begin(),rels.end()),rels.end());
 struct H{size_t operator()(unsigned __int128 x)const{return (size_t)x^(size_t)(x>>64);}}; unordered_set<unsigned __int128,H> S(rels.begin(),rels.end());
 vector<unsigned __int128> keep;
 for(auto m:rels){bool minimal=true;
  // proper submasks
  for(unsigned __int128 sub=(m-1)&m; sub; sub=(sub-1)&m){ if(S.count(sub)){minimal=false;break;} }
  if(minimal) keep.push_back(m);}
 cerr<<"subsets "<<v.size()<<" relations "<<rels.size()<<" minimal "<<keep.size()<<"\n";
 for(auto m:keep){bool first=true;for(int i=2;i<=n;i++)if(m>>(i-2)&1ULL){if(!first)cout<<' ';first=false;cout<<i;}cout<<"\n";}
}
