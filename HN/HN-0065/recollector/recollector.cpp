#include<bits/stdc++.h>
#define int long long
#define f(i , l , r) for(int i = l;i <= r;i ++)
#define d(i , l , r) for(int i = r;i >= l;i --)
#define pii pair<int , int>
#define fi first
#define sc second
#define lowbit(x) ((x)&-(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
using namespace std;
const int N = 5000 + 10 , mod = 998244353;
int n , f[N][N] , g[N][N] , ans , ni[N];
int power(int a,int b){
    int ans = 1 , res = a;
    for(;b;b >>= 1)ans = (ans * ((b & 1) ? res : 1)) % mod , res = res * res % mod;
    return ans;
}
struct edge{
    int u , v , nxt;
}e[N<<1];
int head[N] , tot;
void add(int u,int v){
    e[++tot] = {u , v , head[u]} , head[u] = tot;
}
int F[N] , G[21][N];
void merge(int *f,int *g,int n,int m){
    f(x , 0 , n){
        f(y , 0 , m){
            F[x+y] = (F[x+y] + f[x] * g[y]) % mod;
        }
    }
    f(x , 0 , n + m)f[x] = F[x] , F[x] = 0;
}
int st[N] , h , sz[N] , root , cnt[N];
void solve(int l,int r,int deep){
    if(l == r){
        int v = st[l] , u = root;
        f(x , 0 , sz[v]){
            f(y , 0 , cnt[deep]){
                int p = G[deep][y] * f[v][x] % mod * ni[x + y] % mod * x % mod;
                f[u][x] = (f[u][x] + p) % mod , ans = (ans + p * sz[v]) % mod;
                // if(p > 0){
				// 	cout << u << " -> " << v << " " << p << "\n";
				// }
            }
        }
        return ;
    }
    int mid = l + r >> 1;
    cnt[deep+1] = cnt[deep];
    f(i , 0 , cnt[deep])G[deep + 1][i] = G[deep][i];
    f(i , mid + 1 , r)merge(G[deep + 1] , f[st[i]] , cnt[deep + 1] , sz[st[i]]) , cnt[deep + 1] += sz[st[i]];
    solve(l , mid , deep + 1);
    cnt[deep+1] = cnt[deep];
    f(i , 0 , cnt[deep])G[deep + 1][i] = G[deep][i];
    f(i , l , mid)merge(G[deep + 1] , f[st[i]] , cnt[deep + 1] , sz[st[i]]) , cnt[deep + 1] += sz[st[i]];
    solve(mid + 1 , r , deep + 1);
}
void dfs(int u,int father){
    sz[u] = 0;
    for(int i = head[u];i;i = e[i].nxt){
        int v = e[i].v;
        if(v == father)continue ;
        dfs(v , u);
        sz[u] += sz[v];
    }
    h = 0;
    for(int i = head[u];i;i = e[i].nxt){
		int v = e[i].v;
		if(v == father)continue ;
		st[++h] = v;
	}
    root = u;
    G[0][0] = 1;
    if(h)solve(1 , h , 0);
    sz[u] ++;
    d(i , 1 , sz[u])f[u][i] = f[u][i-1];
    if(sz[u] == 1)f[u][1] = 1;
}
void work(){
	// cout << ni[2] << "\n";
	ans = 0;
    cin >> n;
    f(i , 0 , n){
        f(j , 0 , n){
            f[i][j] = 0;
        }
    }
    f(i  ,1  , n)head[i] = 0;tot = 0;
    f(i , 1 , n - 1){
        int u , v;
        cin >> u >> v;
        add(u , v) , add(v , u);
    }
    dfs(1 , 0);
    int sum  =0;
    f(i , 2 , n)sum = (sum + sz[i]) % mod;
    // f(i , 1 , n){
    //     f(j , 1 , n){
    //         cout << f[i][j] << " ";
    //     }
    //     cout << "\n";
    // }
    cout << (sum - ans + mod) % mod << "\n";
}
signed main(){
	fre("recollector");
    // cout << 5000 * 5000 * 8 / 1024 / 1024 << endl;
    f(i , 1 , 5000)ni[i] = power(i , mod - 2);
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int c , T;cin >> c >> T;
    while(T --)work();
}
/*
Win@2026SX_Day1#AK!

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
* 
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
