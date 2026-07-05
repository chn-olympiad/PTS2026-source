#include<bits/stdc++.h>
using namespace std;
int C, T;

int n, k, m;
string s, t, g;

void Um_nik() {
  cin>> n>> k>> s;
  if(C==1) {
    for(int l=0; l+n<=15; l++) {
      for(int L=0; L<(1<<l); L++) {
        for(int r=0; l+n+r<=15; r++) {
          for(int R=0; R<(1<<r); R++) {
            t.clear(), m=0;
            for(int i=l-1; ~i; i--)
              t.push_back('0'+(L>>i&1));
            t+=s;
            for(int i=r-1; ~i; i--)
              t.push_back('0'+(R>>i&1));
            for(int i=0; i<l+n+r; i++) {
              g.clear();
              for(int j=i; j<l+n+r; j++)
                g.push_back(t[j]), m+=g<s;
            }
            if(m==k) return cout<< t<< '\n', void();
          }
        }
      }
    }
    return cout<< "Impossible\n", void();
  }
  if(C==3) {
    for(int i=n; ; i++) {
      int rt=(i+1)*i/2-1, lt=rt-(i-n+2)*(i-n+1)/2+1;
      if(k<lt) return cout<< "Impossible\n", void();
      for(int j=0; n+j<=i; j++) {
        int rp=rt-j, lp=rp-(i-(n+j))*(j+1);
        if(k<lp||k>rp) break;
        if((rp-k)%(j+1)) continue;
        int ra=(rp-k)/(j+1), la=i-(n+j)-ra;
        t.clear();
        for(int p=0; p<la; p++) t.push_back('0');
        for(int p=0; p<n+j; p++) t.push_back('1');
        for(int p=0; p<ra; p++) t.push_back('0');
        return cout<< t<< '\n', void();
      }
    }
  }
}

int main() {
  cin.tie(nullptr)->sync_with_stdio(0);
  freopen("string.in", "r", stdin);
  freopen("string.out", "w", stdout);
  cin>> C>> T; while(T--) Um_nik();
  return 0;
}
// 11:23 15pts
// 11:57 30pts