#include "starmap.h"
#include <bits/stdc++.h>

using namespace std;

void init(int c, int t); 
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v);
void report(int c);
void invert(vector<int> s);

const int maxn = 505; 
int C, N, M, K, P; 
int e[maxn][maxn];

void init(int c, int t) { C = c; }

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
    N = n; M = m; K = k; P = p;
    for (int i = 0; i < m; ++i) { e[u[i]][v[i]] = e[v[i]][u[i]] = 1; }
    
    int tmp = n * (n - 1) / 2; 
    report(tmp - (tmp % 2 == m % 2 ? 0 : 1));
    
    for (int i = 1; i <= n; ++i) for (int j = 1; j <= n; ++j) { e[i][j] = 0; }
}