#include <bits/stdc++.h>

using namespace std;
int c,T;
int n,kkk;
string s;
bool check(int x,int y,int kk,int hh){
    bool ff = 0;
    for (int i = 1; i <= kk - hh + 1; i++){
            int tt = 0;
        for (int j = i; j <= i + hh - 1; j++){
                int a = ((y&(1 << (kk - j))) > 0);
                int b = ((x&(1 << (i + hh - 1 - j))) > 0);
                if (a != b){
                   tt = 1;
                }
            //if ((x&(1 << (J - 1))) != ((y&(1 << (j - 1))))) hh = 1;
        }
    if (tt == 0) ff = 1;
    }
    if (ff == 0) return false;
    int sum = 0;
    for (int i = 1; i <= kk; i++){
        for (int j = i; j <= kk; j++){
                int tt = 0;
            for (int k = i; k <= min(j,i + hh - 1); k++){
                int a = ((y&(1 << (kk - k))) > 0);
                int b = ((x&(1 << (i + hh - 1 - k))) > 0);
             //   if (i == 2 && j == 2) cout << a << " " << b <<" " << x << " " << (1 << (i + hh - 1 - k)) <<  '\n';
                if (a == b) continue;
                if (a > b){
                    tt = 2;
                    break;
                }
                if (a < b){
                    tt = 1;
                    break;
                }
            }
            if (tt == 1) sum++;
            if (tt == 0) sum+=((j - i + 1) < hh);
        }
    }
  //  cout << sum << " ";
    if (sum == kkk) return true;
    else return false;
}
void solve(){
    cin >> n >> kkk;
    cin >> s;
    int tt = 0;
    for (int i = 0; i < s.size(); i++){
        if (s[i] == '1') tt+=(1 << (s.size() - i - 1));
    }
    if (c <= 3){
       //     cout << check(tt,2,2,1) << " ";
        for (int kk = s.size(); kk <= 15; kk++){
            for (int i = 0; i < (1 << kk); i++){
                 if (check(tt,i,kk,s.size()) == 1){
                    for (int k = 1; k <= kk; k++){
                        if ((i&(1 << (kk - k))) > 0) cout << 1;
                        else cout << 0;
                    }
                    cout << '\n';
                    return ;
                 }
            }
        }
        cout << "Impossible" << '\n';
        return ;
    }
}
int main(){
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
    cin >> c >> T;
    while(T--){
        solve();
    }
   return 0;
}
