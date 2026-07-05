#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int c, t;
namespace A{
    const int N = 20;
    int n, m, a[N], b[N], c[N << 2];
    void solve(){
        while (t--){
            scanf("%d%d", &n, &m);
            for (int i = 1; i <= n; i++){
                scanf("%d", &a[i]);
            }
            for (int i = 1; i <= m; i++){
                scanf("%d", &b[i]);
            }
            int lim = (1 << (n - m));
            bool ansf = false;
            for (int sta = 0; sta < lim; sta++){
                int l = n + 1, r = n * 2;
                for (int i = 1; i <= n; i++){
                    c[i + n] = a[i];
                }
                for (int i = 1; i <= n - m; i++){
                    if (!((sta >> (i - 1)) & 1)){
                        c[r + 1] = (c[l] ^ c[l + 1]);
                        r++, l += 2;
                    }
                    else{
                        c[l - 1] = (c[r] ^ c[r - 1]);
                        l--, r -= 2;
                    }
                }
                bool flag = true;
                for (int i = l; i <= r; i++){
                    if (c[i] != b[i - l + 1]){
                        flag = false;
                        break;
                    }
                }
                if (flag){
                    ansf = true;
                    printf("Yes\n");
                    for (int i = 1; i <= n - m; i++){
                        printf("%d ", ((sta >> (i - 1)) & 1) + 1);
                    }
                    printf("\n");
                    break;
                }
            }
            if (!ansf){
                printf("No\n");
            }
        }
    }
}
namespace B{
    const int N = 3e2 + 5;
    int n, m, a[N], b[N];
    void solve(){
        while (t--){
            scanf("%d%d", &n, &m);
            int sum = 0;
            for (int i = 1; i <= n; i++){
                scanf("%d", &a[i]);
                sum ^= a[i];
            }
            for (int i = 1; i <= m; i++){
                scanf("%d", &b[i]);
            }
            if (sum == b[1]){
                printf("Yes\n");
                for (int i = 1; i <= n - m; i++){
                    printf("1 ");
                }
                printf("\n");
            }
            else{
                printf("No\n");
            }
        }
    }
}
namespace C{
    const int N = 3e2 + 5;
    int n, m, a[N], b[N];
    void solve(){
        while (t--){
            scanf("%d%d", &n, &m);
            int sum1 = 0, sum2 = 0;
            for (int i = 1; i <= n; i++){
                scanf("%d", &a[i]);
                sum1 ^= a[i];
            }
            for (int i = 1; i <= m; i++){
                scanf("%d", &b[i]);
                sum2 ^= b[i];
            }
            if (sum1 == sum2){
                printf("Yes\n");
                for (int i = 1; i <= n - m; i++){
                    printf("1 ");
                }
                printf("\n");
            }
            else{
                printf("No\n");
            }
        }
    }
}
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    scanf("%d%d", &c, &t);
    if (c >= 1 && c <= 2){
        A::solve();
    }
    else if (c == 3){
        B::solve();
    }
    else{
        C::solve();
    }
}