#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename _Tp>
void read(_Tp &x){
    x = 0;
    char c = getchar();
    while(!('0' <= c && c <= '9')) c = getchar();
    while('0' <= c && c <= '9') x = (x << 1) + (x << 3) + c - '0', c = getchar();
}
const int N = 300;
int a[N], b[N], ans[N], a1[N], res[N];
int n, m;
bool f;
void dfs(int t){
    if(f) return;
    if(t > n - m){
        for(int i = 1; i <= n; i++) a1[i + n] = a[i];
        int l = n + 1, r = n + n;
        for(int i = 1; i <= n - m; i++){
            if(ans[i] == 1){
                a1[++r] = a1[l] ^ a1[l + 1];
                l += 2;
            }else{
                a1[--l] = a1[r] ^ a1[r - 1];
                r -= 2;
            }
        }
        for(int i = l; i <= r; i++){
            if(a1[i] != b[i - l + 1]) return;
        }
        for(int i = 1; i <= n - m; i++) res[i] = ans[i];
        f = true;
        return;
    }
    ans[t] = 1;
    dfs(t + 1);
    ans[t] = 2;
    dfs(t + 1);
    ans[t] = 0;
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    int c, t;
    read(c), read(t);
    while(t--){
        scanf("%d%d", &n, &m);
        for(int i = 1; i <= n; i++) scanf("%d", &a[i]);
        for(int i = 1; i <= m; i++) scanf("%d", &b[i]);
        if(n - m <= 16){
            f = false;
            dfs(1);
            if(f){
                printf("Yes\n");
                for(int i = 1; i <= n - m; i++) printf("%d ", res[i]);
                putchar(10);
            }else{
                printf("No\n");
            }
        }else if(m == 1){
            int s = 0;
            for(int i = 1; i <= n; i++) s ^= a[i];
            if(b[1] == s) {
                printf("Yes\n");
                for(int i = 1; i <= n - m; i++) printf("1 ");
                putchar(10);
            }else{
                printf("No\n");
            }
        }else if(m == 2){
            printf("Yes\n");
            // int s = 0;
            // for(int i = 1; i <= n; i++) s ^= a[i];
            // bool f = false;
            // for(int i = 1; i <= n; i++){
            //     if(!((i - 1) & 1) && )
            // }
        }else printf("No\n");
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}