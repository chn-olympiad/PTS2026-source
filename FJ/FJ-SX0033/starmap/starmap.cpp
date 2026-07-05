#include "starmap.h"

const int N = 505;
int a[N][N],b[N][N],c[N];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {

    for (int i = 1;i <= n;++i)
        for (int j = 1;j <= n;++j)
            a[i][j] = b[i][j] = 0;
    for (int i = 1;i <= n;++i) c[i] = 0;
    if (k == 2){
        int res = std::min(n * (n - 1) / 2,m + p);
        report(res);
        for (int i = 0;i < m;++i){
            a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
        }
        int tmp = p;
        for (int i = 1;i <= n;++i){
            for (int j = i + 1;j <= n;++j){
                if (a[i][j] == 0 && tmp){
                    tmp--;
                    invert(std :: vector<int> {i,j});
                }
            }
        } return ;
    }
    if (k == 3){
        for (int i = 0;i < m;++i){
            a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
            b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
        }
        for (int i = 2;i <= n;++i) if (a[1][i]) c[i] = 1;
        for (int i = 2;i <= n;++i)
            for (int j = i + 1;j <= n;++j){
                if (a[i][j] == 0){
                    c[i] ^= 1; 
                    c[j] ^= 1;
                }
            }
        int res = (n - 1) * (n - 2) / 2,pre = -1;
        for (int i = 2;i <= n;++i){
            if (c[i] == 1) ++res;
            if (c[i] == 0){
                if (pre == -1) pre = i;
                else res++,pre = -1;
            }
        }
        report(res);
        for (int i = 2;i <= n;++i){
            if (a[1][i]) c[i] = 1;
            else c[i] = 0;
        }
        for (int i = 2;i <= n;++i)
            for (int j = i + 1;j <= n;++j){
                if (a[i][j] == 0){
                    c[i] ^= 1; 
                    c[j] ^= 1;
                    invert(std::vector<int>{1,i,j});
                }
            }
        pre = -1;
        for (int i = 2;i <= n;++i){
            if (c[i] == 1) ++res;
            if (c[i] == 0){
                if (pre == -1) pre = i;
                else{
                    res++;
                    invert(std::vector<int>{1,pre,i});
                    pre = -1;
                }
            }
        } return ;
    }
    //std::cout << res << std::endl;
    report(n * (n - 1) / 2); 
    /*report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});*/
    return ;
}
