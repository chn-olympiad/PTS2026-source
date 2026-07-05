#include <bits/stdc++.h>
using namespace std;

int c, T, n, K;
const int N = 320, KK = 3010;
char s[N];

namespace solveB{
    int gx[KK];
    int f[KK], fr[KK];
    int main(){
        for(int i = 1; i <= K; ++ i){
            gx[i] = 0;
            for(int j = 1; j < n; ++ j){
                gx[i] += max(0, i - j + 1);
            }
            // if(gx[i] <= K) printf("%d %d\n", i, gx[i]);
        }
        memset(f, 0x3f, sizeof(f));
        f[0] = -1;
        for(int i = n; i <= K; ++ i){
            for(int j = gx[i]; j <= K; ++ j){
                f[j] = min(f[j], f[j-gx[i]] + i + 1);
                if(f[j] == f[j-gx[i]] + i + 1){
                    fr[j] = i;
                }
            }
        }
        f[0] = 0x3f3f3f3f;
        for(int i = 1; i < n; ++ i){
            for(int j = gx[i]; j <= K; ++ j){
                f[j] = min(f[j], f[j-gx[i]] + i + 1);
                if(f[j] == f[j-gx[i]] + i + 1){
                    fr[j] = i;
                }
            }
        }
        if(f[K] == 0x3f3f3f3f){
            puts("Impossible");
        } else {
            while(K){
                for(int i = 1; i <= fr[K]; ++ i){
                    putchar('0');
                }
                K -= gx[fr[K]];
                if(K){
                    putchar('1');
                }
            }
            puts("");
        }
        return 0;
    }
}

// namespace solveC{
// int f[2][N][KK];
// int tr[N][2];

// struct node{
//     int s[N], id;
//     node(){
//         id = 0;
//         memset(s, 0, sizeof(s));
//     }
// } suf[N];
// int pos[N];
// bool cmp(node x, node y){
//     for(int i = 1; ; ++ i){
//         if(x.s[i] != y.s[i]){
//             return x.s[i] < y.s[i];
//         } else if(x.s[i] == -1){
//             return 1;
//         }
//     }
// }

// int main(){
//     scanf("%d%d", &c, &T);
//     while(T --){
//         scanf("%d%d", &n, &K);
//         scanf("%s", s + 1);
//         suf[0].s[1] = -1;
//         suf[0].id = n + 1;
//         for(int i = 1; i <= n; ++ i){
//             for(int j = i; j <= n; ++ j){
//                 suf[i].s[j-i+1] = s[j] - '0';
//             }
//             suf[i].id = i;
//             suf[i].s[n-i+2] = -1;
//         }
//         sort(suf + 1, suf + n + 1, cmp);
//         for(int i = 0; i <= n; ++ i){
//             pos[suf[i].id] = i;
//             tr[i][0] = tr[i][1] = 0;
//         }
//         for(int i = 0; i <= n; ++ i){
//             //calc tr;
//             node now;
//             for(int j = 0; j <= 1; ++ j){
//                 now.s[1] = j;
//                 for(int k = 1; k <= n - suf[i].id + 2; ++ k){
//                     now.s[k+1] = suf[i].s[k];
//                 }
//                 int to = n + 1;
//                 for(int k = 1; k <= n; ++ k){
//                     if(cmp(now, suf[k])){
//                         to = k;
//                         break;
//                     }
//                 }
//                 tr[i][j] = to;
//             }
//         }
//         memset(f, 0x3f, sizeof(f));
//         f[0][0][0] = 0;
//         //hav all, now, sum
//         for(int i = 0; i <= K; ++ i){
//             for(int j = 0; j <= n; ++ j){
//                 for(int k = 0; k <= 1; ++ k){
//                     if(tr[j][0] < pos[n]){
//                         f[k][tr[j][0]][i+] =
//                     }
//                 }
//             }
//         }
//     }
//     return 0;
// }
// }

namespace solveA{
    int st[20];
    bool chk(int x, int y){
        for(int i = 1; i <= n; ++ i){
            if(x+i-1 > y){
                return 1;
            }
            if(st[x+i-1] != s[i] - '0'){
                return st[x+i-1] < s[i] - '0';
            }
        }
        return 0;
    }
    bool sam(int x, int y){
        if(y-x+1 != n) return 0;
        for(int i = 1; i <= n; ++ i){
            if(st[x+i-1] != s[i] - '0') return 0;
        } 
        return 1;
    }
    bool ok(int x, int S){
        for(int i = 1; i <= x; ++ i){
            st[i] = (S>>(i-1))%2;
        }
        int cnt = 0, ok = 0;
        for(int i = 1; i <= x; ++ i){
            for(int j = i; j <= x; ++ j){
                if(chk(i, j)){
                    ++ cnt;
                }
                if(sam(i, j)){
                    ok = 1;
                }
            }
        }
        return (cnt == K) && ok;
    }
    int main(){
        for(int i = 1; i <= 15; ++ i){
            for(int j = 0; j < (1 << i); ++ j){
                if(ok(i, j)){
                    for(int k = 0; k < i; ++ k){
                        printf("%d", (j>>k)%2);
                    }
                    puts("");
                    return 0;
                }
            }
        }
        puts("Impossible");
        return 0;
    }
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    scanf("%d%d", &c, &T);
    while(T --){
        scanf("%d%d", &n, &K);
        scanf("%s", s + 1);
        bool flgB = 1, flgC = 1;
        for(int i = 1; i <= n; ++ i){
            if(s[i] == '1'){
                flgB = 0;
            } else if(s[i] == '0'){
                flgC = 0;
            }
        }
        if(n <= 15 && K <= 200){
            solveA::main();
        } else if(flgB){
            solveB::main();
        }
        //  else {
        //     solveC::main();
        // }
    }
    return 0;
}