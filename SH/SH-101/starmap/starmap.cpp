#include "starmap.h"
const int N = 5e2 + 5, M = 2e5 + 5;
int pp, pos[M][3];
std::vector < int > v;
bool f[N][N];
void init(int c, int t) {
    return;
}
void change(int u, int v){
    f[u][v] ^= 1, f[v][u] ^= 1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u1, std::vector<int> v1) {
    if (k == 3){
        for (int i = 1; i <= n; i++){
            for (int j = 1; j <= n; j++){
                if (i != j){
                    f[i][j] = true;
                }
            }
        }
        for (int i = 0; i < m; i++){
            int u = u1[i], v = v1[i];
            f[u][v] = f[v][u] = false;
        }
        pp = 0;
        int rest = 0;
        for (int i = 1; i <= n; i++){
            int lst = 0;
            for (int j = 1; j < i; j++){
                if (f[i][j]){
                    if (lst){
                        pp++;
                        pos[pp][0] = i, pos[pp][1] = lst, pos[pp][2] = j;
                        change(i, lst), change(i, j), change(j, lst);
                        lst = 0;
                    }
                    else{
                        lst = j;
                    }
                }
            }
            if (lst){
                rest++;
            }
        }
        report(n * (n - 1) / 2 - rest);
        v.resize(3);
        for (int i = 1; i <= pp; i++){
            v[0] = pos[i][0], v[1] = pos[i][1], v[2] = pos[i][2];
            invert(v);
        }
    }
}
