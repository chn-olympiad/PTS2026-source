#include <bits/stdc++.h>
using namespace std;
const int N = 5005;
const int Mod = 998244353;
typedef long long ll;
ll qpow(ll x,ll y){
    ll res = 1;
    for (;y;y >>= 1,x = x * x % Mod) if (y & 1) res = res * x % Mod;
    return res;
}
ll inv[N * 2];
namespace subtask{
    vector<int> E[N];
    int siz[N],n,a[N];
    ll sum[N],p[N][N];
    ll res = 0;
    void init(){
        res = 0;
        for (int i = 1;i <= n;++i) E[i].clear();
        for (int i = 1;i <= n;++i)
            for (int j = 0;j <= n;++j)
                p[i][j] = 0;
    }

    void check(int u,int l,int r,int s){
        if (l > r) return ;
        //cout << l << " " << r << endl;
        if (l == r){
            /*if (a[l] == 17){
                cout << "checker" << endl;
               // cout << sum[u][3] << endl;
                cout << u << endl;
            }*/
            //cout << u << " " << a[l] << endl;
            //cout << sum[u][0] << " " << sum[u][1] << " " << sum[u][2] << " " << sum[u][3] << endl;
            for (int j = 0;j <= s;++j)
                for (int k = 1;k <= siz[a[l]];++k){
                    ll tmp = p[a[l]][k] * sum[j] % Mod * k % Mod * inv[k + j] % Mod;
                    res = res - tmp * siz[a[l]]; res %= Mod;
                    if (res < 0) res += Mod;
                    p[u][k + 1] += tmp;
                    if (p[u][k + 1] >= Mod) p[u][k + 1] -= Mod;
                    //Mod not added
                }

            return ;
        }

        int mid = l + r >> 1;
        vector<int> fsum(s + 5);
        for (int i = 0;i <= s;++i) fsum[i] = sum[i];
        int tmpsiz = 0;
        for (int i = l;i <= mid;++i){
            for (int j = s + tmpsiz;j >= 0;--j){
                for (int k = 1;k <= siz[a[i]];++k){
                    sum[j + k] += sum[j] * p[a[i]][k];
                    sum[j + k] %= Mod;
                } sum[j] = 0;
            } tmpsiz += siz[a[i]];
        } 

        check(u,mid + 1,r,s + tmpsiz);

        for (int i = 0;i <= s;++i) sum[i] = fsum[i];
        for (int i = s + 1;i <= s + tmpsiz;++i) sum[i] = 0;

        tmpsiz = 0;
        for (int i = mid + 1;i <= r;++i){
            for (int j = s + tmpsiz;j >= 0;--j){
                for (int k = 1;k <= siz[a[i]];++k){
                    sum[j + k] += sum[j] * p[a[i]][k];
                    sum[j + k] %= Mod;
                } sum[j] = 0;
            } tmpsiz += siz[a[i]];
        }
        /*if (u == 7){
            cout << "checker" << endl;
            cout << sum[1] << " " << sum[2] << " " << sum[3] << endl;
        }*/

        check(u,l,mid,s + tmpsiz);
        for (int i = 0;i <= s;++i) sum[i] = fsum[i];
        for (int i = s + 1;i <= s + tmpsiz;++i) sum[i] = 0;

        fsum.clear();fsum.resize(0);
    }

    void dfs(int u,int father){
        siz[u] = 1;
        sum[0] = 1;
        for (auto v : E[u]){
            if (v == father) continue;
            dfs(v,u);
            siz[u] += siz[v];
        }

        int cnt = 0;
        for (auto v : E[u]) if (v != father) a[++cnt] = v;

        check(u,1,cnt,0);
        res = (res + (siz[u] - 1));
        if (res >= Mod) res -= Mod;

        if (siz[u] == 1) p[u][1] = 1;
        /*cout << u << endl;
        for (int i = 1;i <= n;++i){
            cout << p[u][i] << " ";
        } cout << endl;*/
    }
    void solve(){
        cin >> n;
        init();

        for (int i = 1;i < n;++i){
            int u,v;
            cin >> u >> v;
            E[u].push_back(v);
            E[v].push_back(u);
        }


        //puts("**************");
        dfs(1,0);

        cout << res << endl;
        return ;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    inv[0] = 1;
    for (int i = 1;i < N * 2;++i) inv[i] = qpow(i,Mod - 2);

    int c,t; cin >> c >> t;
    while (t--) subtask :: solve();
    //cout << 3 * inv[2] % Mod << endl;
    return 0;
}
/*
0 1
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9
*/