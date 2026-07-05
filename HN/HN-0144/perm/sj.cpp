#include<bits/stdc++.h> 
using namespace std;
int p[30005];
signed main(){
  freopen("perm3.in","w",stdout);
  cerr << 0.75 * 5 + 5 + 0.57 * 2 + 0.45 * 6;
  int c = 0,t = 1,n = 200;
  cout << c << " " << t<< "\n";
  mt19937 rnd(time(0));
  for (int i = 1;i <= t;i++){
    cout << n << "\n";
    iota(p,p + n,0);
    /*
    int k = n / 2;
    p[0] = 0;
    p[k] = 1;
    for (int l = k - 1,r = k + 1,j = 2,o = 0;j < n;j++){
      if ((l > 0) && (r < n)){
        (o)?p[l--] = j:p[r++] = j;
        o ^= rnd() % 2;
      }
      else{
        (l > 0)?p[l--] = j:p[r++] = j;
      }
    }
    for (int i = 1;i + 1 < n;i++){
      (rnd() % 2) && (swap(p[i],p[i + 1]),1);
    }
    */
   shuffle(p,p + n,rnd);
    for(int i = 0;i < n;i++){
      cout << p[i] << " ";
    }
    cout << "\n";
  }
}
/*

*/