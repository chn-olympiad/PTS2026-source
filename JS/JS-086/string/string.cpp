#include<bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 2000 + 5;
int cc, tt;
int n, k;
string s;
string t;

void sub0(){
    t = s;
    while(t.size() < 15) t += '0';
    for(int len = n; len <= 15; len++){
        int all = (1 << len) - 1;
        for(int S = 0; S <= all; S++){
            for(int i = 0; i < len; i++){
                if((S >> i) & 1) t[i] = '1';
                else t[i] = '0';
            }
            bool flag = 0;
            int num = 0;
            for(int l = 0; l < len; l++){
                for(int r = l; r < len; r++){
                    if(t.substr(l, r - l + 1) < s) num++;
                    else if(t.substr(l, r - l + 1) == s) flag = 1;
                }
            }

            if(flag && num == k){
                for(int i = 0; i < len; i++) cout << t[i];
                cout << '\n';
                return;
            }
        }
    }
    cout << "Impossible\n";
}

void sub1(){
    int lim = (n - 1) * n / 2 - 1; 
    if(k < lim){
        cout << "Impossible\n";
        return;
    } 
    int cur = k;
    string ans;
    while(k){
        int r = min(n - 1, cur);
        if(!r && k){
            cout << "Impossible\n";
            return;
        }
        int now = (cur * 2 - r + 1) * r / 2;
        if(k < now){
            --cur;
        }
        else{
            k -= now;
            for(int i = 1; i <= cur; i++) ans += '0';
            if(k) ans += '1';
        }
    }
    cout << ans << '\n';
}

void sub2(){

}

void solve(){
    cin >> n >> k;
    cin >> s;
    if(cc <= 3) sub0();
    if(4 <= cc && cc <= 6) sub1();
    else if(7 <= cc && cc <= 9) sub2();
    else cout << "Impossible\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> cc >> tt;
    while(tt--) solve();

    //cout << 1.0 * clock() / CLOCKS_PER_SEC << 's' << endl;
    return 0;
}