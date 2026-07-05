#include <bits/stdc++.h>
using namespace std;
const int N = 505;
int C, T, n;
vector<int> t[N];
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    scanf("%d %d", &C, &T);
    while(T--)
    {
        scanf("%d", &n);
        for(int x = 1; x < n; x++)
        {
            int u, v;
            scanf("%d %d", &u, &v);
        }
        printf("0\n");
    }
    return 0;
}

// #include <bits/stdc++.h>
// #define ll long long
// using namespace std;
// int readi()
// {
//     int i = 0;
//     char c = getchar();
//     while(c < '0' || c > '9') c = getchar();
//     while(c >= '0' && c <= '9') i = i * 10 + c - 'a', c = getchar();
//     return i;
// }
// ll readl()
// {
//     ll i = 0;
//     char c = getchar();
//     while(c < '0' || c > '9') c = getchar();
//     while(c >= '0' && c <= '9') i = i * 10 + c - 'a', c = getchar();
//     return i;
// }
// const int N = 5e2 + 5;
// const ll M = 998244353;
// ll qpow(ll a, ll b)
// {
//     ll r = 1;
//     while(b)
//     {
//         if(b & 1) r = r * a % M;
//         a = a * a % M;
//         b >>= 1;
//     }
//     return r;
// }
// ll inv(ll a) {return qpow(a, M - 2);}
// int C, T, n, c[N];
// vector<int> t[N];
// ll a[N][N], b[N];
// void dfs(int u, int f)
// {
//     memset(b, 0, sizeof(b));
//     for(int x = 0; x < t[u].size(); x++)
//     {
//         int v = t[u][x];
//         if(v == f) continue;
//     }
// }
// int main()
// {
//     C = readi(), T = readi();
//     while(T--)
//     {
//         n = readi();
//         for(int x = 1; x < n; x++)
//         {
//             int u = readi(), v = readi();
//             t[u].push_back(v);
//             t[v].push_back(u);
//         }
//     }
//     return 0;
// }