#include<bits/stdc++.h>
using namespace std;
ifstream fin("string.in");
ofstream fout("string.out");
using ui=unsigned int;
using uli=unsigned long long int;
int main(void){
  ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
  size_t C,T;fin>>C>>T;
  while (T--){
    size_t n;ui k;fin>>n>>k;
    vector<bool> a(n);
    for (auto i:a){
      char c;fin>>c;
      i=c=='1';
    }
    if (count(a.begin(),a.end(),1)==0){
      if (n==1){
        fout<<"Impossible\n";
        continue;
      }
      vector<ui> f(k+1,numeric_limits<ui>::max()/2);
      f[0]=0;
      vector<pair<ui,ui>> from(k+1);
      for (ui i=0;i<k;++i)
        for (ui j=1,s=1;i+s<=k;s+=min<ui>(++j,n-1))
          if ((i!=0||j>=n)&&f[i+s]>f[i]+j+1)
            f[i+s]=f[i]+j+1,from[i+s]={i,j};
      if (f[k]==numeric_limits<ui>::max()/2)
        fout<<"Impossible\n";
      else{
        vector<bool> p;
        for (ui i=k;i;i=from[i].first){
          p.emplace_back(1);
          for (ui j=0;j<from[i].second;++j) p.emplace_back(0);
        }
        reverse(p.begin(),p.end());
        p.pop_back();
        for (auto i:p) fout<<i;
        fout<<'\n';
      }
    }else{
      for (ui l=n;l<=15;++l)
        for (ui b=0;b<(1u<<l);++b){
          vector<bool> s(l);
          for (size_t i=0;i<l;++i) s[i]=(b>>i)&1;
          bool flg=false;
          for (size_t i=n;i<=l;++i) if (equal(a.begin(),a.end(),s.begin()+(i-n))){
            flg=true;
            break;
          }
          if (flg){
            ui c=0;
            for (size_t i=0;i<l;++i) for (size_t j=i;j<l;++j)
              c+=lexicographical_compare(s.begin()+i,s.begin()+j+1,a.begin(),a.end());
            if (c==k){
              for (auto i:s) fout<<i;
              fout<<'\n';
              goto end;
            }
          }
        }
      fout<<"Impossible\n";
    end:;
    }
  }
}