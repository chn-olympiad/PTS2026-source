#include<bits/stdc++.h>
using namespace std;

const int N = 260;

int C, T, n, m, a[N], b[N];
int l, r, c[4 * N];

namespace sub1{
    bool check(int solu){
        l = n + 1, r = 2 * n;
        for(int i = 1; i <= n; i ++){
            c[i + n] = a[i];
        }
        for(int i = 0; i <= n - m - 1; i ++){
            if(((solu >> i) & 1) == 0){
                c[++r] = c[l] ^ c[l + 1];
                l += 2;
            }else{
                c[--l] = c[r] ^ c[r - 1];
                r -= 2;
            }
        }
        for(int i = l; i <= r; i ++){
            if(c[i] != b[i - l + 1]){
                return 0;
            }
        }
        return 1;
    }
    void work(){
        if(n == m){
            for(int i = 1; i <= n; i ++){
                if(a[i] != b[i]){
                    printf("No");
                    return;
                }
            }
            printf("Yes\n\n");
            return;
        }
        for(int solo = 0; solo < (1 << (n - m)); solo ++){
            if(check(solo)){
                printf("Yes\n");
                for(int i = 0; i <= n - m - 1; i ++){
                    printf("%d ", ((solo >> i) & 1) + 1);
                }
                printf("\n");
                return;
            }
        }
        
        printf("No\n");
    }
}

void solve(){
    scanf("%d %d", &n, &m);
    for(int i = 1; i <= n; i ++){
        scanf("%d", &a[i]);
    }
    for(int i = 1; i <= m; i ++){
        scanf("%d", &b[i]);
    }
    sub1::work();
}

int main(){

    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    scanf("%d %d", &C, &T);
    while(T--){
       solve();
    }

    return 0;
}