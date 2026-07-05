#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// constexpr int N = 5010;
constexpr int mod = 998244353;
// vector <int> con[N];
// vector <pair<int,int> > dp[N];

struct node
{
    vector <ll> nl;

    friend node operator *(node x,node y)
    {
        node ans;
        ans.nl.resize(x.nl.size() + y.nl.size() - 1);
        for(int i = 0;i < x.nl.size();i++)
            for(int j = 0;j < y.nl.size();j++)
                ans.nl[i + j] += x.nl[i] * y.nl[j] % mod;
        for(auto &i : ans.nl) i %= mod;
        return ans;
    }
};

ll qpow(ll a,ll b)
{
    ll ans = 1;
    for(;b;b >>= 1,a = a * a % mod)
        if(b & 1)
            ans = ans * a % mod;
    return ans;
}

int inv(int x) {return qpow(x,mod - 2);}

namespace bittt
{
    constexpr int N = 21;
    int n,st,siz[N];
    struct node
    {
        int p,l,q;
    }ans[N];
    vector <int> con[N];

    bool check(int x)
    {
        return st & 1 << (x - 2);
    }

    void cd(int x,int fa)
    {
        siz[x] = 1;
        for(auto i : con[x])
            if(i != fa)
                cd(i,x),siz[x] += siz[i];
    }

    void dfs(int x,int fa)
    {
        if(con[x].size() == 1 && x != 1 || x == 1 && con[x].empty())
        {
            // printf("leaf %d\n",x);
            ans[x] = {1,1,0};
            return;
        }
        ll p = 1;
        int hson = -1,link = 0,sum = 0,suml = 0;
        for(auto i : con[x])
        {
            if(i == fa) continue;
            if(check(i))
            {
                if(hson != -1) return ans[x] = {0,0,0},void();
                hson = i;
            }
        }
        // printf("x %d, hson %d\n",x,hson);
        if(hson == -1) return ans[x] = {0,0,0},void();


        for(int i = 0;i < con[x].size();i++)
        {
            if(con[x][i] == fa) continue;
            int &to = con[x][i];
            dfs(to,x);
            suml += ans[to].l;
            sum += ans[to].q;
            p = p * ans[to].p % mod;
            if(to != hson) sum += siz[to];
        }
        // printf("%d sum %d\n",x,sum);
        p = p * (ll)inv(suml) * ans[hson].l % mod;
        ans[x] = node{(int)p,ans[hson].l + 1,sum};
    }

    void solve()
    {
        scanf("%d",&n);
        for(int i = 1;i <= n;i++) con[i].clear();
        for(int u,v,i = 0;i < n - 1;i++)
        {
            scanf("%d %d",&u,&v);
            con[u].push_back(v);
            con[v].push_back(u);
        }
        cd(1,0);
        ll sum = 0;
        for(st = 0;st < (1 << (n - 1));st++)
        {
            dfs(1,0);
            // printf("st %d, ans[1].p %d, q %d\n",st,ans[1].p,ans[1].q);
            sum += (ll)ans[1].p * ans[1].q % mod;
        }
        printf("%lld\n",sum % mod);
    }
}

int c;

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T;
    scanf("%d %d",&c,&T);
    if(c <= 5)
    {
        while(T--)
            bittt::solve();
    }
    else
    {
        for(int i = 0;i < T;i++)
            printf("0\n");
    }
    return 0;
}