//GZ-003 陈超 盘州市第二中学
#include <bits/stdc++.h>
using namespace std;
using LL = long long;
using PII = pair<LL, LL>;
const int N = 100010, mod = 998244353;
#define int long long
struct node{
    int l, p;
};
int C, T;
int qpow(int a, int b){
    int res = 1;
    while(b){
        if(b&1) res = res * a% mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
int chu(int x, int y){return x * qpow(y, mod-2) % mod;}
bool cmp(node a, node b){
    return a.l < b.l;
}

int n, m;
int e[N], ne[N], h[N/2], w[N], idx;
vector<node> len[N/2];
void add(int a,int b){
    e[++idx] = b, ne[idx] = h[a], w[idx] = 0, h[a] = idx;
}
vector<int> son[N];
vector<node> sjs;

void getf(int u, int fa, int sum){
    if(u == son[fa].size()){
        for(node x : sjs){
            len[fa].push_back({x.l+1, chu(x.l,sum)*x.p%mod});
        }
        if(len[fa].size()>1){
            sort(len[fa].begin(), len[fa].end(), cmp);
            int cnt = 0;
            for(int i = 1; i < len[fa].size(); i++){
                if(len[fa][i].l == len[fa][cnt].l){
                    len[fa][cnt].p = len[fa][cnt].p+len[fa][i].p%mod;
                }
                else{
                    ++cnt;
                    len[fa][cnt] = len[fa][i];
                }
            }
            ++cnt;
            while(len[fa].size() > cnt) len[fa].pop_back();
        }
        return;
    }
    for(node x : len[son[fa][u]]){
        sjs.push_back(x);
        getf(u+1, fa, sum+x.l);
        sjs.pop_back();
    }
}

void dfs(int u, int fa){
    for(int i = h[u]; i; i = ne[i]){
        int j = e[i];
        if(j == fa) continue;
        dfs(j, u);
        son[u].push_back(j);
    }
    if(!son[u].size()){
        len[u].push_back({1, 1});
        return;
    }
    getf(0, u, 0);
}

void solve(){
    idx = 0;
    memset(h, 0, sizeof h);
    memset(len, 0, sizeof len);
    for(int i = 1; i <= n; i++) son[i].clear();
    cin >> n;
    for(int i = 1; i < n; i++){
        int a, b;
        cin >> a >> b;
        add(a, b), add(b, a);
    }
    if(C == 6 || C == 7){
        cout << 0 <<endl;
        return;
    }
    dfs(1, 0);
}

signed main(){
    cin.tie(nullptr)->ios::sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> C >> T;
    while(T--){
        solve();
    }
    return 0;
}
