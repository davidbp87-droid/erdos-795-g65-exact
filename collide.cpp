#include <bits/stdc++.h>
using namespace std;
static unsigned long long splitmix(unsigned long long x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
int main(int argc,char**argv){
 vector<int> A; for(int i=1;i<argc;i++)A.push_back(atoi(argv[i]));
 int m=A.size(); vector<unsigned long long> h(m);
 vector<int> primes; for(int p=2;p<=100;p++){bool pr=true;for(int d=2;d*d<=p;d++)if(p%d==0)pr=false;if(pr)primes.push_back(p);}
 for(int i=0;i<m;i++){int a=A[i];unsigned long long s=0;for(int p:primes){int e=0;while(a%p==0){a/=p;e++;}s+=splitmix(p*1000003ULL)* (unsigned long long)e;}h[i]=s;}
 int m1=m/2;
 unordered_map<unsigned long long,int> mp; mp.reserve(600000);
 int total1=1; for(int i=0;i<m1;i++)total1*=3;
 for(int code=0;code<total1;code++){int c=code;unsigned long long s=0;for(int i=0;i<m1;i++){int d=c%3;c/=3;if(d==1)s+=h[i];else if(d==2)s-=h[i];} if(!mp.count(s))mp[s]=code;}
 int m2=m-m1; int total2=1; for(int i=0;i<m2;i++)total2*=3;
 for(int code=0;code<total2;code++){int c=code;unsigned long long s=0;for(int i=0;i<m2;i++){int d=c%3;c/=3;if(d==1)s+=h[m1+i];else if(d==2)s-=h[m1+i];}
  auto it=mp.find(-s); if(it==mp.end())continue;
  if(code==0&&it->second==0)continue;
  vector<int> X,Y; int c1=it->second; for(int i=0;i<m1;i++){int d=c1%3;c1/=3;if(d==1)X.push_back(A[i]);else if(d==2)Y.push_back(A[i]);}
  int c2=code; for(int i=0;i<m2;i++){int d=c2%3;c2/=3;if(d==1)X.push_back(A[m1+i]);else if(d==2)Y.push_back(A[m1+i]);}
  for(size_t i=0;i<X.size();i++){if(i)cout<<',';cout<<X[i];} cout<<' ';
  for(size_t i=0;i<Y.size();i++){if(i)cout<<',';cout<<Y[i];} cout<<"\n"; return 0;}
 cout<<"NONE\n";
}
