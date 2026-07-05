#include<bits/stdc++.h>
using namespace std;
int n, k, dp[51][2001], nxt[51][2001];
string s;
void c46(){
    int kp, p1, p2, minn, minp;
    memset(dp, 0x3f, sizeof(dp));
    memset(nxt, 0, sizeof(nxt));
    minn = 0x7f7f7f7f;
    minp = -1;
    k -= n * (n - 1) / 2;
    dp[1][0] = 1;
    for(int i = 2; i <= n; i++){
        for(int j = 0; j < min(k + 1, i * (i - 1) / 2); j++)dp[i][j] = dp[i - 1][j];
        for(int j = i * (i - 1) / 2; j <= k; j++){
            p1 = dp[i - 1][j];
            p2 = dp[i][j - i * (i - 1) / 2] + i;
            dp[i][j] = min(p1, p2);
            if(p2 <= p1)nxt[i][j] = 1;
        }
    }
    kp = k;
    for(int i = 1;; i++){
        kp -= (n - 1);
        if(kp < 0)break;
        if(i + dp[n][kp] < minn){
            minn = i + dp[n][kp];
            minp = i;
        }
    }
    if(minp == -1){
        cout << "Impossible\n";
        return;
    }
    for(int i = 1; i <= minp + n - 1; i++)cout << 0;
    p1 = n;
    p2 = k - (n - 1) * minp;
    if(p2)cout << 1;
    while(p2){
        if(nxt[p1][p2] == 1){
            p2 -= p1 * (p1 - 1) / 2;
            for(int i = 1; i < p1; i++)cout << 0;
            if(p2)cout << 1;
        }else p1--;
    }
    cout << "\n";
}
void c13(){
    int cnt;
    string st;
    for(int i = 1; i <= 15; i++){
        for(int j = 0; j < (1 << i); j++){
            st = "";
            for(int l = 0; l < i; l++){
                if(j & (1 << l))st += "1";
                else st += "0";
            }
            if(st.find(s) == -1)continue;
            cnt = 0;
            for(int l = 0; l < i; l++){
                for(int r = l; r < i; r++){
                    for(int p = l; p <= r; p++){
                        if(p - l >= n)break;
                        if(st[p] > s[p - l])break;
                        if(st[p] < s[p - l] || (p == r && p - l < n - 1)){
                            cnt++;
                            break;
                        }
                    }
                }
            }
            if(cnt == k){
                cout << st << "\n";
                return;
            }
        }
    }
    cout << "Impossible\n";
}
void c79(){
    int d;
    for(int i = n; i <= k; i++){
        d = i * (i - 1) / 2 - k;
        if(d <= 0)continue;
        if(d > (i - n + 1) * (i - n + 2) / 2)break;
        //13:24 le
        //pian fen(
        //can not pass the sample #3(
        if(d <= i - n + 1){
            for(int j = 1; j <= i - n + 1 - d; j++)cout << 0;
            for(int j = 1; j <= n; j++)cout << 1;
            for(int j = 1; j < d; j++)cout << 0;
            cout << "\n";
            return;
        }
    }
    cout << "Impossible\n";
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t;
    cin >> c >> t;
    while(t--){
        cin >> n >> k >> s;
        if(s == "0"){
            cout << "Impossible\n";
            continue;
        }
        if(c <= 3)c13();
        else if(4 <= c && c <= 6)c46();
        else if(7 <= c && c <= 9)c79();
        else cout << "Impossible\n";
    }
    return 0;
}
