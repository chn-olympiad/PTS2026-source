#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 LL;


const int N = 205;
int c, T;
int n, k;
int s[N];

int read(){
    int res = 0;
    char ch = getchar();
    while(!(ch >= '0' && ch <= '9')) ch = getchar();
    while(ch >= '0' && ch <= '9'){
        res = res*10+ch-'0';
        ch = getchar();
    }
    return res;
}


namespace subtaskA{
    string t = "";
    unordered_map<string, bool> bk;
    int count(string a){
        int res = 0;
        for(int l = 0; l < a.size(); l++){
            for(int r = l; r < a.size(); r++){
                string tmp = "";
                for(int k = l; k <= r; k++) tmp += a[k];
                // cout << tmp << ' ' << t << ' ' << (int)(tmp < t) << ' ' << res << '\n';
                if(tmp < t) res++;
            }
        }
        return res;
    }
    void solve(){
        t = "";
        for(int i = 1; i <= n; i++) t += s[i]+'0';

        queue<string> Q;
        Q.push(t);
        bk.clear();
        while(Q.size()){
            string a = Q.front();
            Q.pop();

            //cout << a << '\n';
            int res = count(a);
            // cout << res << '\n';
            if(res > k) continue;
            if(res == k){
                printf("%s\n", a.c_str());
                return;
            }
            if(a.size() >= 15){
                break;
            }

            if(!bk[a+'0'])
                Q.push(a+'0'), bk[a+'0'] = 1;
            if(!bk[a+'1'])
                Q.push(a+'1'), bk[a+'1'] = 1;
            if(!bk['0'+a])
                Q.push('0'+a), bk['0'+a] = 1;
            if(!bk['1'+a])
                Q.push('1'+a), bk['1'+a] = 1;
        }
        puts("Impossible");
    }
}
int flag_subtaskB;
namespace subtaskB{
    ll cal(ll l, ll len){
        if(l >= n) l = n-1;
        return l*len-(l-1)*l/2;
    }
    int dp[2005];
    bool dfs(int p){
        if(p == 0) return 1;
        for(int j = 1; j <= 1e9; j++){
            if(p-cal(j,j) < 0) return 0;
            if(dp[p-cal(j,j)]+1+j == dp[p]){
                if(dfs(p-cal(j,j))){
                    if(p-cal(j,j) != 0) putchar('1');
                    for(int i = 1; i <= j; i++) putchar('0');
                    return 1;
                }
            }
        } 
    }
    void solve(){
        if(cal(n,n) > k){
            puts("Impossible");
            return;
        }
        
        memset(dp, 0x3f, sizeof(dp));
        dp[0] = -1;
        for(int i = 1; i <= k; i++){
            for(int j = 1; j <= 1e9; j++){
                if(i-cal(j,j) < 0) break;
                dp[i] = min(dp[i], dp[i-cal(j,j)]+1+j);
            }
        }

        // for(int i = 0; i <= k; i++) printf("%d ", dp[i]);
        // puts("");

        dfs(k);
        puts("");
    }
}
int flag_subtaskC;
namespace subtaskC{
    void solve(){
        puts("");
    }
}
int flag_subtaskD;
namespace subtaskD{
    void solve(){
        puts("");
    }
}


int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    c = read(), T = read();
    

    while(T--){

        n = read(), k = read();
        for(int i = 1; i <= n; i++) scanf("%1d", s+i);
        
        flag_subtaskB = flag_subtaskC = flag_subtaskD = 1;
        if(s[1]) flag_subtaskB = 0, flag_subtaskD = 0;
        else flag_subtaskC = 0;
        for(int i = 2; i <= n; i++){
            if(s[i]) flag_subtaskB = 0;
            if(!s[i]) flag_subtaskC = 0;
            if(!s[i] && s[i-1]) flag_subtaskD = 0;
        }

        if(c == 1 || c == 2 || c == 3) subtaskA::solve();
        else if(flag_subtaskB) subtaskB::solve();
        else if(flag_subtaskC) subtaskC::solve();
        else if(flag_subtaskD) subtaskD::solve();
    }
}