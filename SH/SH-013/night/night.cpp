#include <bits/stdc++.h>
using namespace std;

int c, T, n, m;
const int N = 260;
int a[N], b[N];

namespace solvebf{
    int qr[N*3];
    bool chk(int S){
        int l = N, r = N - 1;
        for(int i = 1; i <= n; ++ i){
            qr[++r] = a[i];
        }
        for(int i = 0; i < n - m; ++ i){
            if((S >> i) & 1){
                qr[++r] = qr[l] ^ qr[l+1];
                l += 2;
            } else {
                qr[--l] = qr[r] ^ qr[r-1];
                r -= 2;
            }
        }
        for(int i = 1; i <= m; ++ i){
            if(qr[l+i-1] != b[i]){
                return 0;
            }
        }
        return 1;
    }
    int main(){
        for(int i = 0; i < (1 << n - m); ++ i){
            if(chk(i)){
                puts("Yes");
                for(int j = 0; j < n - m; ++ j){
                    if((i >> j) & 1){
                        printf("1 ");
                    } else {
                        printf("2 ");
                    }
                }
                puts("");
                return 0;
            }
        }
        puts("No");
        return 0;
    }
}

namespace solvem2{
    int prs[N];
    vector<int> rs;
    int cc(int x, int y, int op){
        while(x + y > 1){
            if(x == 1 && y == 1) return -1;
            else if(x >= 2){
                ++ y;
                x -= 2;
                rs.push_back(op?2:1);
            } else {
                ++ x;
                y -= 2;
                rs.push_back(op?1:2);
            }
        }
        return x == 0 ? 0 : 1;
    }
    bool calc(int x, int y, int op){
        // printf("%d %d %d\n", x, y, op);
        vector<int> ().swap(rs);
        int px = cc(x-1, n-y, 0);
        if(px == -1){
            return 0;
        } else if(px == 0){
            if(cc(0, y-x+1, 1) == op){
                puts("Yes");
                for(auto i : rs) printf("%d ", i);
                puts("");
                return 1;
            }
        } else {
            if(cc(y+x-1, 0, 1) == op){
                puts("Yes");
                for(auto i : rs) printf("%d ", i);
                puts("");
                return 1;
            }
        }
        return 0;
    }
    int main(){
        for(int i = 1; i <= n; ++ i){
            prs[i] = prs[i-1] ^ a[i];
        }
        for(int l = 1; l <= n; ++ l){
            for(int r = l; r <= n; ++ r){
                if((prs[r] ^ prs[l-1]) == b[1]){
                    if(calc(l, r, 0)){
                        return 0;
                    }
                }
                if((prs[r] ^ prs[l-1]) == b[2]){
                    if(calc(l, r, 1)){
                        return 0;
                    }
                }
            }
        }
        puts("No");
        return 0;
    }
}

namespace solveB{
    int can[N];
    int prs[N];
    int cc(int x, int y, int op){
        while(x + y > 1){
            if(x == 1 && y == 1) return -1;
            else if(x >= 2){
                ++ y;
                x -= 2;
            } else {
                ++ x;
                y -= 2;
            }
        }
        return x == 0 ? 0 : 1;
    }
    int pri(int x, int y, int op){
        while(x + y > 1){
            if(x == 1 && y == 1) return -1;
            else if(x >= 2){
                ++ y;
                x -= 2;
                printf("%d ", op ? 2 : 1);
                // rs.push_back(op?2:1);
            } else {
                ++ x;
                y -= 2;
                printf("%d ", op ? 1 : 2);
                // rs.push_back(op?1:2);
            }
        }
        return x == 0 ? 0 : 1;
    }
    void prr(int &x){
        int y = 0;
        while(x + y > 1){
            if(x >= 2){
                ++ y;
                x -= 2;
                printf("2 ");
            } else {
                ++ x;
                y -= 2;
                printf("1 ");
            }
            if(x == 0){
                x = y;
                return;
            }
        }
    }
    void prrr(int x){
        int y = 0;
        swap(x, y);
        while(x + y > 1){
            if(x >= 2){
                ++ y;
                x -= 2;
                printf("2 ");
            } else {
                ++ x;
                y -= 2;
                printf("1 ");
            }
        }
    }

    //mod3 = 1 can end at the same side
    int f[N][N];
    int fr[N][N];
    int main(){
        for(int i = 1; i <= n; ++ i){
            prs[i] = prs[i-1] ^ a[i];
            // printf("%d %d\n", i, prs[i]);
        }
        if(m == 3){
            puts("Yes");
            int l = 0, r = n - 3;
            while(l + r > 1){
                if(l == r && r == 1){
                    printf("1 2 ");
                    l = r = 0;
                } else if(l >= 2){
                    printf("1 ");
                    l -= 2;
                    ++ r;
                } else {
                    printf("2 ");
                    r -= 2;
                    ++ l;
                }
            }
            if(l == 1){
                printf("1 ");
            } else if(r == 1){
                printf("2 ");
            }
            puts("");
            return 0;
        }
        memset(f, 0, sizeof(f));
        memset(fr, 0, sizeof(fr));
        f[2][2] = 1;
        f[3][3] = 1;
        for(int i = 1; i <= n; ++ i){
            for(int j = 0; j < m; ++ j){
                for(int k = 0; k < i; ++ k){
                    if(f[k][j] && (prs[i] ^ prs[k]) == b[j+1] && i-k > 1 && (i-k) % 3 == 1){
                        // printf("%d %d\n", i, j+1);
                        f[i][j+1] = 1;
                        fr[i][j+1] = k;
                    }
                }
            }
        }
        if(f[n][m] == 1){
            puts("Yes");
            vector<int> sz;
            int nx = n, ny = m;
            while(fr[nx][ny]){
                // printf("%d %d\n", fr[nx][ny]+1, nx);
                sz.push_back(nx - fr[nx][ny]);
                nx = fr[nx][ny];
                -- ny;
            }
            for(int i = 0; i < sz.size(); ++ i){
                prr(sz[i]);
            }
            for(int i = sz.size() - 1; i >= 0; -- i){
                prrr(sz[i]);
            }
            puts("");
            return 0;
        }
        puts("No");
        return 0;
    }
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &c, &T);
    while(T --){
        scanf("%d%d", &n, &m);
        int xum = 0;
        for(int i = 1; i <= n; ++ i){
            scanf("%d", &a[i]);
            xum ^= a[i];
        }
        for(int i = 1; i <= m; ++ i){
            scanf("%d", &b[i]);
            xum ^= b[i];
        }
        if(xum != 0){
            puts("No");
        } 
        else if(n <= 16){
            solvebf::main();
        } else if(m == 1){
            puts("Yes");
            for(int i = 1; i <= n - m; ++ i){
                printf("1 ");
            }
            puts("");
        } else if(m == 2){
            solvem2::main();
        } 
        else if(c <= 11){
            solveB::main();
        }
    }
    return 0;
}