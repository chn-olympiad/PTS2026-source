#include <bits/stdc++.h>
#include "starmap.h"

using namespace std;

int mat[501][501];
vector<vector<int > > means;

void init(int c, int t) {
    return ;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    memset(mat, 0, sizeof(mat));
    for (int x : u)
        for (int y : v)
            mat[x][y] = mat[y][x] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (i != j)
            for (int k = 1; k <= n; k++)
                if (k != i && k != j) 
                if (!mat[i][k] && !mat[j][k]) {
                    vector<int > V(3); V[0] = i, V[1] = j, V[2] = k;
                    means.push_back(V);
                    if (!mat[i][j])
                        mat[i][k] = mat[j][k] = mat[i][j] = 1;
                    else
                        mat[i][k] = mat[j][k] = 1, mat[i][j] = 0;
                }
    int sum = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            sum += mat[i][j]; 
    report(sum / 2);
    for (vector<int > s : means)
        invert(s);
}