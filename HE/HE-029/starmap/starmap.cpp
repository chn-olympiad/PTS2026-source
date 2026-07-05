#include "starmap.h"
#include <vector>
#include <cstring>
#include <iostream>

using namespace std;

const int N = 510;

int C, T;
bool d[N][N];
vector <vector <int>> qw;
void init(int c, int t) {
    C = c, T = t;
    return ;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if (k == 3)
    {
        memset(d, 0, sizeof(d));
        for (int i = 0; i < m; i++) d[u[i] - 1][v[i] - 1] = d[v[i] - 1][u[i] - 1] = 1;
        int tmp = 0;
        for (int w = 0; w < p; w++)
        {
            tmp = 0;
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    for (int k = j + 1; k < n; k++)
                    {
                        if (!d[i][j] + !d[j][k] + !d[i][k] > 1)
                        {
                            d[i][j] ^= 1, d[j][k] ^= 1, d[i][k] ^= 1, tmp = 1;
                            vector <int> t;
                            t.push_back(i + 1);
                            t.push_back(j + 1);
                            t.push_back(k + 1);
                            qw.push_back(t);
                        }
                    }
                }
            }
            if (!tmp) break;
        }
        int ans = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) ans += d[i][j];
        report(ans);
        for (int i = 0; i < (int)qw.size(); i++) invert(qw[i]);
        qw.clear();
    }
    else
    {
        memset(d, 0, sizeof(d));
        for (int i = 0; i < m; i++) d[u[i] - 1][v[i] - 1] = d[v[i] - 1][u[i] - 1] = 1;
        for (int q = 0; q < p; q++)
        {
            bool fl = 0;
            for (int i = 0; i < (1 << n); i++)
            {
                if (__builtin_popcount(i) != k) continue;
                int w = 0, _w = 0;
                for (int j = 0; j < n; j++)
                {
                    if (!((i >> j) & 1)) continue;
                    for (int k = j + 1; k < n; k++)
                    {
                        if (!((i >> k) & 1)) continue;
                        if (d[j][k]) ++w;
                        else ++_w;
                    }
                }
                if (w < _w)
                {
                    vector <int> _;
                    for (int j = 0; j < n; j++)
                    {
                        if (!((i >> j) & 1)) continue;
                        _.push_back(j + 1);
                        for (int k = 0; k < n; k++)
                        {
                            if (!((i >> k) & 1)) continue;
                            d[j][k] ^= 1;
                        }
                    }
                    fl = 1;
                    qw.push_back(_);
                    break;
                }
            }
            if (!fl) break;
        }
        for (int q = 0; q < p; q++)
        {
            bool fl = 0;
            for (int i = 0; i < (1 << n); i++)
            {
                if (__builtin_popcount(i) != k - 1) continue;
                for (int j = 0; j < n; j++)
                {
                    if (((i >> j) & 1)) continue;
                    for (int k = j + 1; k < n; k++)
                    {
                        if (((i >> k) & 1)) continue;
                        int w = 0, _w = 0;
                        for (int t = 0; t < n; t++)
                        {
                            if (!((i >> t) & 1)) continue;
                            if (d[j][t]) ++w;
                            else ++_w;
                            if (d[k][t]) ++w;
                            else ++_w;
                        }
                        if (w < _w)
                        {
                            for (int t = 0; t < n; t++)
                            {
                                if (!((i >> t) & 1)) continue;
                                d[t][j] ^= 1, d[j][t] ^= 1;
                                d[t][k] ^= 1, d[k][t] ^= 1;
                            }
                            break;
                        }
                    }
                }
            }
            if (!fl) break;
        }
        int tmp = 0;
        for (int w = 0; w < p; w++)
        {
            tmp = 0;
            for (int i = 0; i < n; i++)
            {
                for (int j = i + 1; j < n; j++)
                {
                    for (int k = j + 1; k < n; k++)
                    {
                        for (int l = k + 1; l < n; l++)
                        {
                            if (!d[i][j] + !d[k][l] + !d[i][k] + !d[j][l] >= 2)
                            {
                                d[i][j] ^= 1, d[k][l] ^= 1, d[i][k] ^= 1, d[j][l] ^= 1, tmp = 1;
                                // vector <int> t;
                                // t.push_back(i + 1);
                                // t.push_back(j + 1);
                                // t.push_back(k + 1);
                                // qw.push_back(t);
                            }
                        }
                    }
                }
            }
            if (!tmp) break;
        }
        int ans = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) ans += d[i][j];
        report(ans);
        for (int i = 0; i < (int)qw.size(); i++) invert(qw[i]);
        qw.clear();
    }
}
