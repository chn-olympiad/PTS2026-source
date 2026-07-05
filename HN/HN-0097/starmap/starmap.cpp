#include "starmap.h"
#include <bits/stdc++.h>
#define PII std::pair<int,int>
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
#define all(v) v.begin(),v.end()
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }
const int N = 505;

void init(int c, int t) {
    return;
}

std :: mt19937 rnd (time (0));

int maxi , now_maxi , n , k , p ;
std :: vector < std :: vector <int> > ans , res ;
std :: vector <int> per ;
bool e[N][N] , g[N][N];

inline void SA ()
{
    int now = 0;
    double t = 1e3;
    while (now < p && t > 1e-3)
    {
        std :: shuffle (all (per) , rnd);
        static std :: vector <int> K ; K.clear ();
        for (int i = 0; i < k ; i++) K.push_back (per[i]);
        std :: sort (all (K));

        for (auto i : K) for (auto j : K)
        {
            if (j >= i) break;
            now_maxi -= e[j][i];
            e[j][i] ^= 1;
            now_maxi += e[j][i];
        }

        res.push_back (K);
        now++;

        if (now_maxi > maxi) maxi = now_maxi , ans = res;
        else if (exp ((now_maxi - maxi) / t) > rand () * 1.0 / RAND_MAX)
        {
            now--;
            res.pop_back ();
            for (auto i : K) for (auto j : K)
            {
                if (j >= i) break;
                now_maxi -= e[j][i];
                e[j][i] ^= 1;
                now_maxi += e[j][i];
            }
        }

        t = t * 0.99;
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v)
{
    std :: srand (time (0));
    ::n = n , ::k = k , :: p = p;
    per.clear () , ans.clear () , res.clear ();
    maxi = 0 , now_maxi = 0;
    fro (i , 1 , n) fro (j , 1 , n) g[i][j] = 0 , e[i][j] = 0;
    for (int i = 0; i < m; i++)
    {
        if (u[i] > v[i]) std :: swap (u[i] , v[i]);
        e[u[i]][v[i]] = 1;
    }
    fro (i , 1 , n) fro (j , i + 1 , n) g[i][j] = e[i][j] ,  maxi += e[i][j];
    for (int i = 1; i <= n; i++) per.push_back (i);
    fro (op , 1 , 100)
    {
        fro (i , 1 , n) fro (j , i + 1 , n) e[i][j] = g[i][j] , now_maxi += e[i][j];
        SA ();
        res.clear () , now_maxi = 0;
    }
    report (maxi);
    for (auto i : ans) 
    {
        // for (auto j : i) std :: cout << j << " ";
        // std :: cout << '\n';
        invert (i);
    }
}
