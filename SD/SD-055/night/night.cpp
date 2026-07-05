#include<bits/stdc++.h>
using namespace std;
ifstream fin("night.in");
ofstream fout("night.out");
using ui=unsigned int;
using uli=unsigned long long int;
int main(void){
  ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
  size_t C,T;fin>>C>>T;
  while (T--){
    size_t n,m;
    fin>>n>>m;
    vector<ui> a(n),b(m);
    for (ui& i:a) fin>>i;
    for (ui& i:b) fin>>i;
    if (n==m){
      fout<<(a==b?"YES\n\n":"NO\n");
      continue;
    }
    if (m==1){
      if (accumulate(a.begin(),a.end(),0u,bit_xor<ui>())==b[0]){
        fout<<"YES\n";
        for (size_t i=0;i<n-m;++i) fout<<"1 ";
        fout<<'\n';
      }else fout<<"NO\n";
      continue;
    }
    if (n<=16){
      for (ui d=0;d<(1u<<(n-m));++d){
        deque<ui> q(a.begin(),a.end());
        for (ui i=0;i<n-m;++i)
          if ((d>>i)&1u){
            ui x=q.back();q.pop_back();
            ui y=q.back();q.pop_back();
            q.emplace_front(x^y);
          }else{
            ui x=q.front();q.pop_front();
            ui y=q.front();q.pop_front();
            q.emplace_back(x^y);
          }
        if (equal(q.begin(),q.end(),b.begin())){
          fout<<"YES\n";
          for (ui i=0;i<n-m;++i) fout<<((d>>i)&1)+1<<' ';
          fout<<'\n';
          goto end;
        }
      }
      fout<<"NO\n";
      end:;
      continue;
    }
  }
}