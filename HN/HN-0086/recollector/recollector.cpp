#include<bits/stdc++.h>
using namespace std;
using ll = long long;
const ll mod = 998244353;
const int N = 5001;
int c, t, n, sz[N], le[N], high[N];
vector<int> e[N];
struct modint{
    ll a;
    modint():a(0){}
    modint(int b):a(b){if (a<0 || a>=mod) a%=mod; if (a<0) a+=mod;}
    modint(ll b):a(b){if (a<0 || a>=mod) a%=mod; if (a<0) a+=mod;}
    modint(const modint& x):a(x.a){};
    modint operator+(const modint& b)const{return a+b.a;}
    modint operator-(const modint& b)const{return a-b.a;}
    modint operator*(const modint& b)const{return a*b.a;}
    modint& operator+=(const modint& b){return *this = *this + b;}
    modint& operator*=(const modint& b){return *this = *this * b;}
    modint qpow(ll b)const{
        modint ans = 1, res = a;
        while(b){
            if (b&1) ans *= res;
            res *= res;
            b >>= 1;
        }
        return ans;
    }
    modint inv()const{return qpow(mod-2);}
    modint operator/(const modint& b)const{return (*this)*b.inv();}
} f[N], g[N], h[N][N], p[N], pre[N];
modint operator-(int a, const modint& b) {return modint(a)-b;}
void dfs(int u, int fa){
    vector<int> tmp;
    sz[u] = 1;
    high[u] = 0;
    for(auto v:e[u]){
        if (v==fa) continue;
        tmp.push_back(v);
        dfs(v, u);
        sz[u] += sz[v];
        high[u] = max(high[u], high[v]);
    }
    int k = tmp.size();
    if (!k){
        le[u] = 1;
        high[u] = 1;
        h[u][1] = 1;
        return;
    }
    ++high[u];
    // calculate p
    for(int l=1;l<=n;++l) p[l] = h[tmp[0]][l];
    for(int i=1;i<k;++i){
        int v = tmp[i];
        for(int l=1;l<=n;++l) pre[l] = p[l], p[l] = 0;
        for(int l=1;l<=n;++l){
            for(int li=0;l+li<=sz[u] && li<=high[v];++li) p[l+li] += pre[l] * h[v][li];
        }
    }
    // tot
    int tot = 0;
    for(auto v:tmp) tot += le[v];
    // calculate h
    for(auto v:tmp){
        for(int L=1;L<=sz[u];++L) for(int l=1;l<=high[v]&&l+tot-le[v]<=L;++l) {
            //if (u==1) cout << "L=" << L << " l=" << l << " v=" << v << " h=" << h[v][l].a << " p=" << p[L].a << '\n';
            h[u][l+1] += h[v][l] * p[L] * l / L;
        }
    }
    // calculate le
    for(le[u]=0;le[u]<=high[u] && h[u][le[u]].a==0;++le[u]);
    /*cout << u << " has p is : ";
    for(int l=1;l<=n;++l) cout << p[l].a << ' ';
    cout << endl;
    cout << u << " has h is : ";
    for(int l=1;l<=n;++l) cout << h[u][l].a << ' ';
    cout << endl;
    cout << u << " le " << le[u] << '\n';*/
    // calculate f
    for(auto v:tmp){
        f[v] = 0;
        for(int L=1;L<=sz[u];++L) for(int l=1;l<=high[v]&&l+tot-le[v]<=L;++l) f[v] += p[L] * l / L * h[v][l];
    }
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j) h[i][j] = 0;
            f[i] = g[i] = 0;
        }
        for(int i=1;i<=n;++i) e[i].clear();
        for(int i=1;i<n;++i){
            int u, v; cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1, 0);
        //cout << "The f is "; for(int i=1;i<=n;++i) cout << f[i].a << ' '; cout << '\n';
        modint ans = 0;
        for(int i=2;i<=n;++i) ans += sz[i] - f[i] * sz[i];
        cout<<ans.a<<'\n';
    }
    return 0;
}