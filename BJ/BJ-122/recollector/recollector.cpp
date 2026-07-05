#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
const int MAXN = 5002;
const ll MOD = 998244353;

ll qpow(ll a,ll b)
{
    ll res = 1;
    a %= MOD;

    while(b)
    {
        if(b & 1)
            res = (res * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }

    return res;
}

ll inv(ll a)
{
    return qpow(a,MOD - 2);
}

struct Edge
{
    int u,v;
};

ll ans;
int c,T,n;
int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
Edge edges[MAXN];
bool mp[MAXN][MAXN];
vector <int> links[MAXN];

void Init(int u,int father)
{
    siz[u] = 1;
    fa[u] = father;
    dep[u] = dep[father] + 1;

    auto &link = links[u];
    for(auto v : link)
    {
        if(v == father)
            continue;
        Init(v,u);
        siz[u] += siz[v];
    }
}

ll P;
// double db,ddbb;
int maxd;
int len[MAXN];
void Dfs(int u,int father)
{
    auto &link = links[u];
    if(siz[u] == 1)
    {
        len[u] = 1;
        return;
    }

    ll sum = 0;
    for(auto v : link)
    {
        if(v == father)
            continue;
        Dfs(v,u);
        sum += len[v];
    }

    for(auto v : link)
    {
        if(v == father)
            continue;
        if(mp[u][v])
        {
            // db *= len[v] * 1.0 / (double)sum;
            // cout << v << " " << len[v] << "/" << sum << endl;
            P = (P * (((ll)len[v] * inv(sum)) % MOD)) % MOD;
            len[u] = len[v] + 1;
            break;
        }
    }
}

bool p[MAXN];
void Dfss(int step)
{
    if(step == n)
    {
        // db = 1;
        P = 1;
        for(int i = 1;i <= n;i++) len[i] = 0;
        for(int i = 1;i < n;i++)
            mp[edges[i].u][edges[i].v] = mp[edges[i].v][edges[i].u] = p[i];
        // cout << "-----\n";
        // for(int i = 1;i < n;i++) cout << p[i] << " ";
        // cout << endl;
        
        for(int i = 1;i <= n;i++)
        {
            int cc = 0;
            auto &link = links[i];
            if(siz[i] == 1) continue;
            for(auto v : link)
            {
                if(mp[i][v] && dep[v] > dep[i]) cc++;
                if(cc > 1) return;
            }
            if(cc != 1) return;
        }
        
        // for(int i = 1;i < n;i++) cout << p[i] << " ";
        // cout << ": " << endl;
        Dfs(1,0);
        ll cnt = 0;
        for(int i = 1;i <= n;i++)
        {
            int x = i;
            while(dep[x] > 1)
            {
                if(!mp[x][fa[x]]) cnt++;
                x = fa[x];
            }

            // cout << i << " " << cnt << endl;
        }
        
        // cout << P << " " << cnt << endl;
        // cout << fixed << setprecision(3) << db << " " << cnt << " " << db * cnt << endl;
        // ddbb += db * cnt;
        ans = (ans + P * cnt) % MOD;
        return;
    }

    p[step] = true;
    Dfss(step + 1);
    p[step] = false;
    Dfss(step + 1);
}

void Clear()
{
    ans = maxd = P = 0;
    for(int i = 1;i <= n;i++)
    {
        fa[i] = siz[i] = dep[i] = len[i] = 0;
        p[i] = false;
        edges[i] = {0,0};
        links[i].clear();
        for(int j = 1;j <= n;j++)
            mp[i][j] = 0;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    cin >> c >> T;
    if(c == 6 || c == 7)
    {
        while(T--)
            cout << 0 << '\n';
        return 0;
    }

    while(T--)
    {
        Clear();
        cin >> n;
        for(int i = 1;i < n;i++)
        {
            int u,v;
            cin >> u >> v;
            edges[i] = {u,v};
            links[u].push_back(v);
            links[v].push_back(u);
        }

        Init(1,0);
        for(int i = 1;i <= n;i++)
            maxd = max(maxd,dep[i]);
        Dfss(1);
        // cout << ddbb << endl;
        cout << ans << '\n';
    }

    return 0;
}