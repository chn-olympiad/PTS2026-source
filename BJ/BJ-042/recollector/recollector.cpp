#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 998244353;
const int NR = 1500, MR = 1500;
int c, T, n;
struct fruc
{
    int f1, f2;
}l[NR + 7];
int p[NR + 7][NR + 7], inv[5010];
int ver[MR * 2+ 7], head[NR + 7], nxt[MR * 2 + 7], tot = 0;
int fa[NR + 7], w[NR + 7], lok[NR + 7];
bool flag[NR + 7];
int ans = 0;

int calc(int a, int b)
{
    int mul = 1;
    while(b)
    {
        if(b&1) mul = (mul * a) % MOD;
        a = (a * a) % MOD;
        b >>= 1;
    }
    return mul;
}

void add(int u, int v)
{
    ver[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int father)
{
    w[u] = 1;
    for(int i = head[u]; i; i = nxt[i])
    {
        int v = ver[i];
        if(v == father) continue;
        fa[v] = u, lok[u]++;
        dfs(v, u);
        w[u] = w[u] + w[v];
    }
}

void bfs(int ct, int u, int num, int sum, int pt)
{
    if(!u)
    {
        int bas = 1;
        for(int i = 1; i <= num - 1; i++)
        {
            bas = (l[i].f1 * inv[sum]) % MOD;
            p[ct][l[i].f1 + 1] = (p[ct][l[i].f1 + 1] + ((pt * bas) % MOD)) % MOD;
            ans = (ans + ((w[ct] - w[l[i].f2] - 1) * ((bas * pt) % MOD)) % MOD) % MOD;
            //cout << ct << " " << pt << " " << bas << endl;
        }
        return;
    }
    for(int i = 1; i <= n; i++)
    {
        //printf("%lld %lld %lld\n", ct, ver[u], p[ver[u]][i]);
        if(!p[ver[u]][i]) continue;
        l[num].f1 = i, l[num].f2 = ver[u];
        if(ver[nxt[u]] != fa[ct]) bfs(ct, nxt[u], num + 1, sum + i, (pt * p[ver[u]][i]) % MOD);
        else bfs(ct, nxt[nxt[u]], num + 1, sum + i, (pt * p[ver[u]][i]) % MOD);
    }
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out" , "w", stdout);
    for(int i = 1; i <= 5000; i++)
        inv[i] = calc(i, MOD - 2);
    cin >> c >> T;
    while(T--)
    {
        memset(p, 0, sizeof(p));
        memset(head, 0, sizeof(head));
        memset(fa, 0, sizeof(fa));
        memset(flag, true, sizeof(flag));
        memset(w, 0, sizeof(w));
        tot = 0, ans = 0;
        cin >> n;
        int x, y;
        for(int i = 1; i <= n - 1; i++)
        {
            scanf("%lld%lld", &x, &y);
            add(x, y), add(y, x);
        }
        dfs(1, 0);
        queue<int> q;
        for(int i = 1; i <= n; i++)
            if(w[i] == 1)
            {
                flag[i]= false;
                p[i][1] = 1;
                lok[fa[i]]--;
                if(lok[fa[i]] == 0)
                {
                    flag[fa[i]] = false;
                    q.push(fa[i]);
                }
            }
        while(q.size())
        {
            x = q.front(); q.pop();
            y = fa[x];
            if(ver[head[x]] != fa[x]) bfs(x, head[x],1,0,1);
            else bfs(x, nxt[head[x]],1,0,1);
            lok[y]--;
            if(lok[y] == 0)
            {
                flag[y] = false;
                q.push(y);
            }
        }
        cout << ans << endl;
    }
    return 0;
}
