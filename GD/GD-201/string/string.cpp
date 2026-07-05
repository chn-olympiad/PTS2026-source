#include <bits/stdc++.h>
#define int long long
#define LL long long
using namespace std;
char gc(){return getchar(); }
LL read(){
    LL x = 0, s = 1;
    scanf("%lld", &x); return x;
    char ch = gc();
    while(ch < '0' || ch > '9')s = ch == '-' ? -1 : s, ch = gc();
    while('0' <= ch && ch <= '9')x = (x << 1ll) + (x << 3ll) + (ch ^ 48), ch = gc();
    return x * s;
}

const int N = 110;
const int K = 3100;
const int INF = 7000;

int cid;

int n, k;
string str;
int s[N];

string ans;
int va(int le){return le < n ? (le * (le + 1)) >> 1 : ((le + le - (n - 1) + 1) * (n - 1)) >> 1; }

namespace A{
    int g[N];
    int check(int le){
        int gv = 0, ct = 0;
        for(int i = 0; i < le; i ++){
            for(int j = 1; j <= n && i + j <= le; j ++){
                if(s[j] == g[i + j]){
                    if(j < n)ct ++;
                    if(j == n)gv = 1;
                }
                else{
                    if(s[j] > g[i + j])ct += le - (i + j) + 1;
                    break;
                }
            }
        }
        return gv && ct == k;
    }

    void funca(){
        for(int i = n; i <= 15; i ++){
            for(int v = 0; v < (1 << i); v ++){
                for(int j = 1; j <= i; j ++)g[j] = 1 & (v >> (j - 1));
                if(check(i)){
                    for(int j = 1; j <= i; j ++)ans += g[j] + '0';
                    return ;
                }
            }
        }
    }
}

namespace B{
    int f[K];
    string gta;
    void gts(int x){
        if(x == 0)return ;
        for(int i = 1; va(i) <= x && i < INF; i ++)
            if(f[x - va(i)] + i + 1 == f[x]){
                gta += '1';
                for(int j = 1; j <= i; j ++)gta += '0';
                gts(x - va(i));
                break;
            }

    }
    void funcb(){
        for(int i = 0; i <= k; i ++)f[i] = INF;
        f[0] = 0;
        for(int i = 1; i <= k; i ++){
            for(int j = 1; va(j) <= i && j < INF; j ++)
                f[i] = min(f[i - va(j)] + j + 1, f[i]);
        }
        for(int i = n; va(i) <= k && i < INF; i ++){

            if(ans.size() == 0 || ans.size() > i + f[k - va(i)]){
                gta.clear();
                for(int j = 1; j <= i; j ++)gta += '0';
                gts(k - va(i)), ans = gta;
            }
        }
    }
}

int tov(int le){return ((1 + le) * le) >> 1; }
namespace C{
    bool f[INF][K][2];

    int pl = 0;
    void gts(int i, int j, int o){
        ans += '0' + o;
        if(o){
            if(j - (n - 1) >= 0){
                if(f[i - 1][j - (n - 1)][1]){gts(i - 1, j - (n - 1), 1); return ; }
                int tv = n - 1 + tov(i - 1) - tov(i - n);
                if(j - tv >= 0 && f[i - n][j - tv][0]){
                    for(int z = 1; z <= n - 1; z ++)ans += '1';
                    gts(i - n, j - tv, 0);
                    return ;
                }
            }
            if(n - 1 + tov(i - 1) == j){
                for(int z = 1; z <= n - 1; z ++)ans += '1';
                for(int z = 1; z <= i - n; z ++)ans += '0';
                return ;
            }
        }
        else gts(i - 1, j - i, f[i - 1][j - i][1]);
    }

    void check(){
//        int cnt = 0;
//        for(int i = 1; i <= ans.size(); i ++){
//            if(i >= n){
//                int gv = 1;
//                for(int j = i; j > i - n; j --)gv &= ans[j - 1] == '1';
//                if(gv){cnt += n - 1; cerr << n - 1 << "  "; continue; }
//            }
//            cnt += i;
//
//            cerr << i << " ";
//        }
//
//        cerr << "CNT:" << cnt << "\n";
    }

    void funcc(){
        memset(f, 0, sizeof f);
        for(int i = 1; i <= INF - 10; i ++){
            for(int j = 1; j <= k; j ++){
                if(j - i >= 0)f[i][j][0] |= f[i - 1][j - i][0] | f[i - 1][j - i][1];
                if(i >= n){
                    if(j - (n - 1) >= 0){
                        f[i][j][1] |= f[i - 1][j - (n - 1)][1];
                        int tv = n - 1 + tov(i - 1) - tov(i - n);
                        if(j - tv >= 0)f[i][j][1] |= f[i - n][j - tv][0];
                    }
                    if(n - 1 + tov(i - 1) == j)f[i][j][1] = 1;
                }
            }
            if(f[i][k][0]){gts(i, k, 0); break; }
            if(f[i][k][1]){gts(i, k, 1); break; }
        }

        check();
    }
}



void solve(int tid){
    n = read(); k = read(); cin >> str;

    for(int i = 1; i <= n; i ++)s[i] = str[i - 1] - '0';

    if(str == "0"){puts("Impossible"); return ; }
    if(va(n) > k){puts("Impossible"); return ; }
    ans.clear();

    if(4 <= cid && cid <= 6) B::funcb();
    else if(7 <= cid && cid <= 9)C::funcc();
    else A::funca();

    if(!ans.size())puts("Impossible");
    else cout << ans << "\n";
}

signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    cid = read(); int tii = read();
    for(int z = 1; z <= tii; z ++)solve(z);
    return 0;
}
