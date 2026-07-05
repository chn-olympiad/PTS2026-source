#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

typedef vector<int> vi;

void init(int c, int t)
{

}

bool deg[505], occ[505][505];
bitset<505> E[505];
int TOT;
void upd(int u, int v) { deg[u] ^= 1, deg[v] ^= 1, E[u].flip(v), E[v].flip(u); }
void myreport(int x) { TOT = x; report(x); }

int stk[505], K, tp;
vi S;

void op()
{
    bitset<505> tmp; tmp.reset();
    for (int x : S) tmp[x] = 1;
    for (int x : S)
    {
        E[x] ^= tmp, E[x][x].flip();
        deg[x] ^= (K & 1);
    }
    invert(S);
}

void op2()
{
    bitset<505> tmp; tmp.reset();
    for (int x : S) tmp[x] = 1;
    for (int x : S)
    {
        E[x] ^= tmp, E[x][x].flip();
        deg[x] ^= (K & 1);
    }

    int A = 0, B = 0;
    for (int i = 1; i <= K + 3; i++)
        if (!tmp[i])
        {
            if (!A) A = i; else B = i;
        }
    occ[A][B] ^= 1;
}

void myflip(int x, int i)
{
    S[0] = i;
    for (int j = x + 1; j <= tp; j++) S[j - x] = stk[j];
    int nw = 1, tmp = tp - x + 1; tp = x;
    for (int j = tmp; j <= K; j++)
    {
        while (nw == i || E[i][nw]) nw++;
        S[j] = nw, stk[++tp] = nw, nw++;
    }
    op();
}

void myflip2(int x)
{
    for (int i = x + 1; i <= tp; i++) S[i - x - 1] = stk[i];
    int tmp = tp - x, nw = 1; tp = x;
    for (int i = tmp; i <= K; i++)
    {
        while ((deg[nw] & 1)) nw++;
        S[i] = nw, stk[++tp] = nw, nw++;
    }
    op2();
}

void starmap(int n, int m, int k, int p, vi U, vi V)
{
    K = k - 1;
    for (int i = 1; i <= n; i++) deg[i] = (n - 1) & 1;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) E[i][j] = (i != j);
    for (int i = 0; i < m; i++) upd(U[i], V[i]);
    if ((k & 3) == 2) myreport(n * (n - 1) / 2);
    else if ((k & 3) == 3)
    {
        vi vec = {};
        int cnt = 0; for (int i = 1; i <= n; i++) if (deg[i] & 1) cnt++, vec.emplace_back(i); cnt >>= 1;
        myreport(n * (n - 1) / 2 - cnt);
        for (int i = 0; i < vec.size(); i += 2) upd(vec[i], vec[i + 1]);
    }
    else if((k & 3) == 0)
    {
        int ed = n * (n - 1) / 2 - m;
        myreport(n * (n - 1) / 2 - (ed & 1));
        if (ed & 1) upd(1, 2);
    }
    else
    {
        vi vec = {};
        int cnt = 0; for (int i = 1; i <= n; i++) if (deg[i] & 1) cnt++, vec.emplace_back(i); cnt >>= 1;
        if (!cnt)
        {
            int ed = n * (n - 1) / 2 - m;
            if (ed & 1) myreport(n * (n - 1) / 2 - 3);
            upd(1, 2), upd(2, 3), upd(1, 3);
        }
        else
        {
            int ed = n * (n - 1) / 2 - m - cnt;
            if (ed & 1)
            {
                myreport(ed + m - 1);
                for (int i = 1; i <= n; i++)
                    if (i != vec[0] && i != vec[1]) { upd(i, vec[0]), upd(i, vec[1]); break; }
                for (int i = 2; i < vec.size(); i += 2) upd(vec[i], vec[i + 1]);
            }
            else
            {
                myreport(ed + m);
                for (int i = 0; i < vec.size(); i += 2) upd(vec[i], vec[i + 1]);
            }
        }
    }

    S.resize(k);
    for (int i = n; i > k + 2; i--)
    {
        tp = 0;
        for (int j = 1; j < i; j++) if (E[i][j]) stk[++tp] = j;
        while (tp >= K)
        {
            S[0] = i;
            for (int j = 1; j < k; j++) S[j] = stk[tp--];
            op();
        }

        if (tp)
        {
            if (K & 1)
            {
                if (tp & 1)
                {
                    while (tp < K) myflip(0, i), myflip(1, i);
                    myflip(0, i);
                }
                else
                {
                    while (tp) myflip(1, i), myflip(0, i);
                }
            }
            else
            {
                while (tp) myflip(1, i), myflip(0, i);
            }
        }
    }


    for (int i = 1; i <= k + 2; i++) for (int j = 1; j <= k + 2; j++) occ[i][j] = 0;
    if ((k & 3) == 3)
    {
        int totm = 0; pair<int, int> ps;
        for (int i = 1; i <= k + 2; i++) for (int j = i + 1; j <= k + 2; j++) if (E[i][j]) totm++, ps = make_pair(i, j);
        if (totm & 1)
        {
            S[0] = ps.first, S[1] = ps.second; int nw = 2;
            for (int i = 1; i <= k + 2; i++) if (i != S[0] && i != S[1] && nw < k) S[nw++] = i;
            op2();
        }
    }
    else if (!(k & 1))
    {
        tp = 0;
        for (int i = 1; i <= k + 2; i++) if (deg[i] & 1) stk[++tp] = i;
        while (tp >= k)
        {
            for (int i = 0; i < k; i++) S[i] = stk[tp--];
            op2();
        }
        while (tp) myflip2(1), myflip2(0);

        if ((k & 3) == 2)
        {
            int totm = 0;
            for (int i = 1; i <= k + 2; i++) for (int j = i + 1; j <= k + 2; j++) if (E[i][j]) totm++;
            if (totm & 1)
            {
                bitset<505> tmp; tmp.reset();
                for (int i = 1; i <= k + 2; i++) tmp[i] = 1;
                for (int i = 1; i <= k + 2; i++) E[i] ^= tmp, E[i][i].flip(), deg[i] ^= 1;
            }
        }
    }

    for (int i = 1; i <= k + 2; i++)
        for (int j = i + 1; j <= k + 2; j++) if (E[i][j]) occ[i][j] ^= 1;
    for (int i = 1; i <= k + 2; i++)
        for (int j = i + 1; j <= k + 2; j++)
        {
            if (!occ[i][j]) continue;
            int nw = 0, x = i, y = j;
            for (int t = 1; t <= k + 2; t++) if (t != x && t != y) S[nw++] = t;
            invert(S);
        }
}