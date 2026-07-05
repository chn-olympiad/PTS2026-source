#include<bits/stdc++.h>
using namespace std;
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 2010;
int C, T, n, k, len, f[N], g[N], v[N], w[N];
string s, t, ans;
bool check(){
    bool ha = 0;
    for(int i = 0; i + n - 1 < t.size(); i ++){
        bool fl = 1;
        rep(j, 1, n)if(t[i + j - 1] != s[j]){fl = 0;break;}
        if(fl)ha = 1;
    }
    if(!ha)return 0;
    int cnt = 0;
    for(int i = 0; i < t.size(); i ++){
        bool fl = 0;
        for(int j = i; j < t.size(); j ++){
            if(j - i + 1 > n)break;
            if(!fl && t[j] > s[j - i + 1])break;
            if(t[j] < s[j - i + 1]){
                cnt += t.size() - j;
                break;
            }
            if(j - i + 1 != n)cnt ++;
        }
    }
    return cnt == k;
}
void dfs(int x){
    if(check()){
        if((int)t.size() < len){
            len = t.size();
            ans = t;
        }
        return;
    }
    if(x >= len)return;
    t += '1';
    dfs(x + 1);
    t.pop_back();
    t += '0';
    dfs(x + 1);
    t.pop_back();
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    cin >> C >> T;
    while(T --){
        cin >> n >> k >> s;
        s = ' ' + s;
        if(C >= 1 && C <= 3){
            len = 16, t = "";
            dfs(1);
            if(len < 16)cout << ans << '\n';
            else cout << "Impossible\n";
        }else if(C >= 4 && C <= 6){
            k -= n * (n + 1) / 2 - 1;
            if(k < 0)cout << "Impossible\n";
            else{
                int ss = 0;
                rep(i, 1, k){
                    ss += min(n - 1, i);
                    w[i] = i + 1, v[i] = ss;
                }
                memset(f, 0x3f, sizeof f);
                f[0] = 0;
                rep(i, 1, k)rep(j, v[i], k){
                    if(f[j] > f[j - v[i]] + w[i]){
                        g[j] = i;
                        f[j] = f[j - v[i]] + w[i];
                    }
                }
                bool fl = 0;
                len = 1e7, ans = "";
                rep(ba, 0, k){
                    int kk = k - ba * (n - 1);
                    if(kk < 0)break;
                    if(f[kk] != 0x3f3f3f3f){
                        fl = 1;
                        string ss = "";
                        int now = g[kk];
                        rep(i, 1, n + ba)ss += '0';
                        while(kk){
                            ss += '1';
                            rep(i, 1, now)ss += '0';
                            kk -= v[now];
                            now = g[kk];
                        }
                        if(ss.size() < len)len = ss.size(), ans = ss;
                    }
                }
                if(!fl)cout << "Impossible\n";
                else cout << ans << '\n';
            }
        }else{
            cout << "Impossible\n";
        }
    }
    return 0;
}