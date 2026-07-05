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
// #define opc pop_back()
#define y1 Special_Week
#define y2 Silence_Suzuka
#define inf 3423423423423423422ll
#define MAX_N 2222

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

int cid;
int n, m;
ll a[MAX_N], b[MAX_N];
int lb, rb;
int sp[MAX_N], tot;

bool dfs()
{
    if(rb - lb + 1 == m)
    {
        bool flag = 1;
        for(int i = lb; flag && i <= rb; i++)
            if(a[i] != b[i - lb + 1])
                flag = 0;
        return flag;
    }
    sp[++tot] = 1;
    ll a1 = a[lb], a2 = a[lb + 1];
    a[++rb] = (a1 ^ a2), lb += 2;
    if(dfs())
        return 1;
    tot--;
    lb -= 2, rb--;
    a[lb] = a1, a[lb + 1] = a2;

    sp[++tot] = 2;
    a1 = a[rb], a2 = a[rb - 1];
    a[--lb] = (a1 ^ a2), rb -= 2;
    if(dfs())
        return 1;
    tot--;
    rb += 2, lb++;
    a[rb] = a1, a[rb - 1] = a2;
    return 0;
}

void oM1()
{
    for(int i = n + 1; i <= 2 * n; i++)
        a[i] = a[i - n];
    lb = n + 1, rb = 2 * n, tot = 0;
    if(dfs())
    {
        printf("Yes\n");
        if(!tot)
            printf("\n");
        else
            for(int i = 1; i <= tot; i++)
                printf("%d%c", sp[i], " \n"[i == tot]);
        return;
    }
    printf("No\n");
}

bool dp0[256][256][256]; // 1...2...1...
int lst0[256][256][256];
int opc[256][256][256]; // 1/2
bool opr[256][256][256]; // flipped?
ll ax[MAX_N];

void addt(int i1, int j1, int k1, int op, int tr, int i, int j, int k)
{
    if(dp0[i1][j1][k1])
        opc[i][j][k] = op, opr[i][j][k] = tr, dp0[i][j][k] = 1, lst0[i][j][k] = ((i1 << 16) | (j1 << 8) | k1);
}

void oM2()
{
    ax[0] = 0;
    for(int i = 1; i <= n; i++)
        ax[i] = (ax[i - 1] ^ a[i]);
    if(ax[n] != (b[1] ^ b[2]))
    {
        printf("No\n");
        return;
    }
    int l = 0, r = 0;
    for(int i = 1; i <= n; i++)
        for(int j = i; j <= n; j++)
            if(dp0[i - 1][j - i + 1][n - j] && ((ax[i - 1] ^ ax[j]) == b[2]))
            {
                l = i, r = j;
                break;
            }
    if(l)
    {
        printf("Yes\n");
        tot = 0;
        int i = l - 1, j = r - l + 1, k = n - r;
        bool flag = 0;
        while(!(i == 1 && j == 1 && !k))
        {
            int v = opc[i][j][k];
            int ni = (lst0[i][j][k] >> 16), nj = ((lst0[i][j][k] >> 8) & 255), nk = (lst0[i][j][k] & 255);
            if(flag)
                sp[++tot] = 3 - v;
            else
                sp[++tot] = v;
            if(opr[i][j][k])
                flag = !flag;
            i = ni, j = nj, k = nk;
        }
        if(!tot)
            printf("\n");
        else
            for(int i = tot; i; i--)
                printf("%d%c", sp[i], " \n"[i == 1]);
        return;
    }
    l = 0, r = 0;
    for(int i = 1; i <= n; i++)
        for(int j = i; j <= n; j++)
            if(dp0[n - j][j - i + 1][i - 1] && ((ax[i - 1] ^ ax[j]) == b[1]))
            {
                l = i, r = j;
                break;
            }
    if(l)
    {
        printf("Yes\n");
        tot = 0;
        int i = n - r, j = r - l + 1, k = l - 1;
        bool flag = 1;
        while(!(i == 1 && j == 1 && !k))
        {
            int v = opc[i][j][k];
            int ni = (lst0[i][j][k] >> 16), nj = ((lst0[i][j][k] >> 8) & 255), nk = (lst0[i][j][k] & 255);
            if(flag)
                sp[++tot] = 3 - v;
            else
                sp[++tot] = v;
            if(opr[i][j][k])
                flag = !flag;
            i = ni, j = nj, k = nk;
        }
        if(!tot)
            printf("\n");
        else
            for(int i = tot; i; i--)
                printf("%d%c", sp[i], " \n"[i == 1]);
        return;
    }
    printf("No\n");
}

void oM()
{
    n = read();
    m = read();
    for(int i = 1; i <= n; i++)
        a[i] = read();
    for(int i = 1; i <= m; i++)
        b[i] = read();
    if(1 <= cid && cid <= 2)
        oM1();
    else if(m == 1)
    {
        ll sum = 0;
        for(int i = 1; i <= n; i++)
            sum ^= a[i];
        if(sum == b[1])
        {
            printf("Yes\n");
            if(n == m)
                printf("\n");
            else
                for(int i = 1; i <= n - m; i++)
                    printf("%d%c", 1, " \n"[i == n - m]);
        }
        else
            printf("No\n");
        return;
    }
    else if(m == 2)
        oM2();
}

void oC()
{
    ;
}

void oE()
{
    dp0[1][1][0] = 1;
    int n = 251;
    for(int sum = 3; sum <= n; sum++)
        for(int i = 0; i <= sum; i++)
            for(int j = 0; i + j <= sum; j++)
            {
                int k = sum - i - j;
                if(!j || (!i && !k))
                    continue;
                dp0[i][j][k] = 0;
                if(i >= 2)
                    addt(i - 2, j, k + 1, 1, 0, i, j, k);
                if(k >= 2)
                    addt(i + 1, j, k - 2, 2, 0, i, j, k);
                if(!i && j >= 2) // j - 2, k, 1
                    addt(1, k, j - 2, 1, 1, i, j, k);
                if(!k && j >= 2) // 1, i, j - 2
                    addt(j - 2, i, 1, 2, 1, i, j, k);
            }
}

int main()
{
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    oE();
    cid = read();
    int T = read();
    while(T--)
        oM(), oC();
    return 0;
}
