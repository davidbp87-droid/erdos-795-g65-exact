#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){
 int n=atoi(argv[1]); int target=atoi(argv[2]); const char* relfile=argv[3];
 vector<unsigned __int128> R; ifstream in(relfile); string line;
 while(getline(in,line)){unsigned __int128 m=0; stringstream ss(line); int a; while(ss>>a)m|=(unsigned __int128)1<<(a-2); R.push_back(m);}
 auto energy=[&](const vector<int>&A){unsigned __int128 m=0;for(int a:A)m|=(unsigned __int128)1<<(a-2);int e=0;for(auto r:R)if((r&~m)==0)e++;return e;};
 mt19937 rng(12345);
 vector<int> forced; for(int p=n/2+1;p<=n;p++){bool pr=true;for(int d=2;d*d<=p;d++)if(p%d==0)pr=false;if(pr)forced.push_back(p);}
 vector<int> pool; for(int a=2;a<=n;a++) if(find(forced.begin(),forced.end(),a)==forced.end())pool.push_back(a);
 int best=1e9;
 for(int restart=0;restart<1000;restart++){
  shuffle(pool.begin(),pool.end(),rng);
  vector<int> A=forced; for(int i=0;i<target-(int)forced.size();i++)A.push_back(pool[i]);
  int E=energy(A);
  for(int it=0;it<200000;it++){
   if(E==0){sort(A.begin(),A.end());cout<<"E0";for(int a:A)cout<<' '<<a;cout<<"\n";return 0;}
   int oi=forced.size()+rng()%(A.size()-forced.size());
   int inn=2+rng()%(n-1);
   if(find(A.begin(),A.end(),inn)!=A.end())continue;
   int out=A[oi]; A[oi]=inn; int Eb=energy(A);
   double T=max(0.02,0.7*(1-it/200000.0));
   if(Eb<=E || uniform_real_distribution<>(0,1)(rng)<exp(-(Eb-E)/T)) E=Eb; else A[oi]=out;
   if(E<best){best=E;sort(A.begin(),A.end());cout<<"restart "<<restart<<" it "<<it<<" E "<<E;for(int a:A)cout<<' '<<a;cout<<"\n"<<flush;sort(A.begin(),A.end());}
  }
  cout<<"restart "<<restart<<" best "<<best<<"\n"<<flush;
 }
}
