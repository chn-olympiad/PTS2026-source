#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <bitset>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <random>
#define ll long long
#define o1 first
#define o2 second
#define omp make_pair
#define opb push_back
#define opc pop_back()
#define y1 Special_Week
#define y2 Silence_Suzuka
#define inf 3423423423423423422ll
#define MAX_N 156
#define MAX_K 2009
#define MAX_NK 234

using namespace std;

ll read()
{
    ll x = 0;
    char c = 0;
    bool v = 0;
    do
    {
        c = getchar();
        if(c == '-')
            v = 1;
    } while(c < '0' || c > '9');
    do
    {
        x = (x << 3) + (x << 1) + (c - '0');
        c = getchar();
    } while(c >= '0' && c <= '9');
    return v ? -x : x;
}

char gtc()
{
    char c = 0;
    while(c <= ' ' && c != EOF)
        c = getchar();
    return c;
}

int n, k;
bool s[MAX_N];
int fail[MAX_N], lcps[MAX_N];

struct ress
{
    int tc;
    int v0, v1, vk;
};

ress res[MAX_N][2];

void solvek(int t, bool z)
{
    int pc = t, tc = 0;
    while(pc && (pc == n || s[pc + 1] != z))
        pc = fail[pc];
    if(s[pc + 1] == z)
        tc = pc + 1;
    int v0 = 0, v1 = 0, vk = 0;
    for(int i = t; ; i = fail[i])
    {
        if(i != n)
        {
            if(i == n - 1 && s[i + 1] == z)
                v1++;
            else if(s[i + 1] == z)
                vk++;
            else if(s[i + 1] < z)
                v1++;
            else if(s[i + 1] > z)
                v0++;
        }
        if(!i)
            break;
    }
    res[t][z] = (ress){tc, v0, v1, vk};
}

void kmpinit()
{
    fail[1] = 0;
    for(int i = 2; i <= n; i++)
    {
        int p = fail[i - 1];
        while(p && s[p + 1] != s[i])
            p = fail[p];
        if(s[p + 1] == s[i])
            fail[i] = p + 1;
        else
            fail[i] = 0;
    }
    for(int i = 1; i <= n; i++)
    {
        lcps[i] = 0;
        for(int j = i; j <= n && s[j] == s[j - i + 1]; j++)
            lcps[i]++;
    }
    for(int i = 0; i <= n; i++)
        for(int j = 0; j < 2; j++)
            solvek(i, j);
}

struct node
{
    int i;
    bool flag;
    int j, t;
};

node getnxt(const node a, bool z)
{
    node b;
    ress r = res[a.t][z];
    b.t = r.tc;
    b.flag = (a.flag || b.t == n);
    b.j = a.j + r.v0;
    b.i = a.i + a.j + r.v0 + r.vk;
    return b;
}

int node_to_int(const node a)
{
    return ((a.i * 2 + a.flag) * 256 + a.j) * 256 + a.t;
}

node int_to_node(int x)
{
    node a;
    a.t = (x & 255), x >>= 8;
    a.j = (x & 255), x >>= 8;
    a.flag = (x & 1), x >>= 1;
    a.i = x;
    return a;
}

unsigned char vis[MAX_K][2][MAX_NK][MAX_N]; // 1: last, 2: visited
int lst[MAX_K][2][MAX_NK][MAX_N];
int que[MAX_K * MAX_NK * MAX_N * 2];
int t0;

void solve()
{
    t0 = -1;
    int top = 0, bot = 0;
    vis[0][0][0][0] = 2, que[top++] = node_to_int((node){0, 0, 0, 0});
    while(top != bot)
    {
        int x = que[bot++];
        node a = int_to_node(x);
        if(a.i == k && a.flag && t0 == -1)
        {
            t0 = x;
            return;
        }
        node a0 = getnxt(a, 0), a1 = getnxt(a, 1);
        //printf(": %d %d %d %d\n%d %d %d %d\n%d %d %d %d\n", a.i, (int)a.flag, a.j, a.t, a0.i, (int)a0.flag, a0.j, a0.t, a1.i, (int)a1.flag, a1.j, a1.t);
        if(a0.i <= k && (a0.j <= n + 2 || (a0.j - n - 2) * (a0.j - n - 2) <= 2 * a0.i) && !(vis[a0.i][a0.flag][a0.j][a0.t] & 2))
        {
            lst[a0.i][a0.flag][a0.j][a0.t] = x, vis[a0.i][a0.flag][a0.j][a0.t] = 2;
            que[top++] = node_to_int(a0);
        }
        if(a1.i <= k && (a1.j <= n + 2 || (a1.j - n - 2) * (a1.j - n - 2) <= 2 * a1.i) && !(vis[a1.i][a1.flag][a1.j][a1.t] & 2))
        {
            lst[a1.i][a1.flag][a1.j][a1.t] = x, vis[a1.i][a1.flag][a1.j][a1.t] = 3;
            que[top++] = node_to_int(a1);
        }
    }
}

void oM()
{
    n = read();
    k = read();
    for(int i = 1; i <= n; i++)
        s[i] = (gtc() == '1');
    kmpinit();
    solve();
    if(t0 == -1)
    {
        printf("Impossible\n");
        return;
    }
    int tot = 0, x = t0;
    while(1)
    {
        node a = int_to_node(x);
        if(!a.i && !a.j && !a.flag && !a.t)
            break;
        que[++tot] = (vis[a.i][a.flag][a.j][a.t] & 1);
        x = lst[a.i][a.flag][a.j][a.t];
    }
    for(int i = tot; i; i--)
        printf("%d", que[i]);
    printf("\n");
}

void oC()
{
    memset(vis, 0, sizeof(vis));
    t0 = 0;
    memset(fail, 0, sizeof(fail));
    memset(res, 0, sizeof(res));
    memset(s, 0, sizeof(s));
    memset(lcps, 0, sizeof(lcps));
}

void oE()
{
    ;
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    oE();
    read();
    int T = read();
    while(T--)
        oM(), oC();
    return 0;
}
