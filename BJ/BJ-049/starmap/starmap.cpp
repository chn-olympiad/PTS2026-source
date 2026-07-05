#include "starmap.h"

#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <vector>
#include <bitset>
#include <cstdlib>
#include <ctime>
#include <random>
#define ll long long
#define o1 first
#define o2 second
#define omp make_pair
#define opb push_back
#define opc pop_back()
#define y1 Tokai_Teio
#define y2 Mejiro_McQueen
#define inf 3423423423423423422ll
#define MAX_N 522

using namespace std;

int cid;
int n, m, k;
bitset<MAX_N> G[MAX_N];
bitset<MAX_N> G0[MAX_N];
int deg[MAX_N];

void oM()
{
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            if(G[i][j])
                deg[i]++;
    int res = 0;
    if((k & 3) == 2)
        res = n * (n - 1) / 2;
    else if(!(k & 3))
    {
        res = n * (n - 1) / 2;
        if((res & 1) != (m & 1))
            res--;
    }
    else
    {
        res = n * (n - 1) / 2;
        int cnt = 0;
        for(int i = 1; i <= n; i++)
            if((deg[i] & 1) != ((n - 1) & 1))
                cnt++;
        res -= cnt / 2;
    }
    report(res);
    if(k == 3)
    {
        for(int i = 1; i <= n; i++)
            G0[i] = G[i];
        int lst = 0;
        for(int i = 1; i <= n; i++)
            if((deg[i] & 1) != ((n - 1) & 1))
            {
                if(!lst)
                    lst = i;
                else
                {
                    G0[i].flip(lst), G0[lst].flip(i);
                    lst = 0;
                }
            }
        vector<int> vec;
        for(int i = 2; i <= n; i++)
            for(int j = i + 1; j <= n; j++)
                if(!G0[i][j])
                {
                    vec.clear();
                    vec.opb(1), vec.opb(i), vec.opb(j);
                    invert(vec);
                }
        return;
    }
}

void oC()
{
    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= n; j++)
            G[i].reset(j);
    for(int i = 0; i <= n; i++)
        deg[i] = 0;
}

void oE()
{
    ;
}

void init(int c, int t)
{
    oE();
    cid = c;
}

void starmap(int N, int M, int K, int p, std::vector<int> u, std::vector<int> v)
{
    n = N, k = K, m = M;
    for(int i = 0; i < m; i++)
        G[u[i]].set(v[i]), G[v[i]].set(u[i]);
    oM();
    oC();
}
