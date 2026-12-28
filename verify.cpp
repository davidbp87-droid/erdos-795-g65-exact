// Exact check: A has distinct subset products iff no disjoint nonempty X,Y with prod(X)=prod(Y),
// iff no signed assignment in {-1,0,1}^A, not all zero, with prod_{+}=prod_{-}.
// Meet in the middle with reduced fractions (num,den) in unsigned __int128 (exact, no hashing of values).
#include <bits/stdc++.h>
using namespace std;
using u128=unsigned __int128;
u128 ugcd(u128 a,u128 b){while(b){u128 r=a%b;a=b;b=r;}return a;}
struct PairHash{size_t operator()(const pair<unsigned long long,unsigned long long>&p)const{return p.first*1000003ULL^p.second;}};
bool has_collision(const vector<int>&A){
 int m=A.size()/2;
 unordered_map<pair<unsigned long long,unsigned long long>,char,PairHash> left;
 // store reduced fraction as string key via map of pair<u128,u128> with custom hash on low/high
 struct H{size_t operator()(const pair<u128,u128>&p)const{return (size_t)p.first^(size_t)(p.first>>64)^((size_t)p.second<<1)^(size_t)(p.second>>64);}};
 unordered_map<pair<u128,u128>,char,H> L;
 long long total=1; for(int i=0;i<m;i++)total*=3;
 for(long long code=0;code<total;code++){long long t=code;u128 num=1,den=1;bool nz=false;
  for(int i=0;i<m;i++){int d=t%3;t/=3;if(d==1){num*=A[i];nz=true;}else if(d==2){den*=A[i];nz=true;}}
  u128 g=ugcd(num,den); L[{num/g,den/g}]|=nz?1:0;}
 int r=A.size()-m; total=1; for(int i=0;i<r;i++)total*=3;
 for(long long code=0;code<total;code++){long long t=code;u128 num=1,den=1;bool nz=false;
  for(int i=0;i<r;i++){int d=t%3;t/=3;if(d==1){den*=A[m+i];nz=true;}else if(d==2){num*=A[m+i];nz=true;}}
  u128 g=ugcd(num,den); auto it=L.find({num/g,den/g});
  if(it!=L.end()&&(nz||it->second)) return true;}
 return false;
}
int main(){
 vector<int>A={13,19,21,22,24,25,29,30,31,33,34,37,41,43,46,47,49,53,54,59,61,63,64,65};
 if(A.size()!=24||has_collision(A)){cout<<"FAIL witness24\n";return 1;}
 cout<<"witness 24 in [65]: distinct subset products OK\n";
 vector<int>B=A;
 for(auto [p,lo]:vector<pair<int,int>>{{67,25},{71,26},{73,27},{79,28},{83,29}}){
   for(int a:B) if(a%p==0){cout<<"FAIL prime divides\n";return 1;}
   B.push_back(p);
   if((int)B.size()!=lo||has_collision(B)){cout<<"FAIL witness "<<lo<<"\n";return 1;}
   cout<<"witness "<<lo<<" in ["<<p<<"]: OK\n";}
 vector<pair<string,vector<int>>> controls={
  {"with 1",[&]{auto v=A;v.push_back(1);return v;}()},
  {"dense 2..25",[]{vector<int>v;for(int i=2;i<=25;i++)v.push_back(i);return v;}()},
  {"2,4,8 relation",{2,4,8,37,41,43,47,53,59,61}},
  {"22=2*11",{2,11,22,37,41,43,47,53,59,61}}};
 for(auto&[name,C]:controls){ if(!has_collision(C)){cout<<"FAIL control "<<name<<"\n";return 1;}
   cout<<"negative control rejected: "<<name<<"\n";}
 cout<<"ALL CHECKS PASS\n"; return 0;
}
