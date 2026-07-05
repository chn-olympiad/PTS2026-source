#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 300;
int n, m, a[N], b[N];
int pxor[N];

int s[N], L, R;

bool chk(int S){
    L = n, R = n + n - 1;
    for(int i = L; i <= R; i++)
        s[i] = a[i - L + 1];
    for(int i = 1; i <= n - m; i++){
        int op = ((S >> (i - 1)) & 1) + 1;
        if(op == 1){
            int val = s[L] ^ s[L + 1];
            s[++R] = val, L += 2;
        }
        else{
            int val = s[R] ^ s[R - 1];
            s[--L] = val, R -= 2;
        }
    }
    for(int i = L; i <= R; i++)
        if(s[i] != b[i - L + 1])return 0;
    return 1;
}

bool col[N];
int stk[N], p;

void do1(int len){
    int c = col[1];
    for(int i = 1; i <= len - 2; i++)col[i] = col[i + 2];
    col[len - 1] = c;
}

void do2(int len){
    int c = col[len];
    for(int i = len - 1; i; i--)col[i] = col[i - 1];
    col[1] = c;
}

void solve(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= m; i++)
        cin >> b[i];
    if(m == 1){
        int val = 0;
        for(int i = 1; i <= n; i++)val ^= a[i];
        if(val == b[1]){
            printf("Yes\n");
            for(int i = 1; i < n; i++)
                printf("2 ");
            printf("\n");
        }
        else{
            printf("No\n");
        }
        return;
    }
    if(n > 16 && m == 2){
        int val = 0;
        for(int i = 1; i <= n; i++)val ^= a[i];
        if(val != (b[1] ^ b[2]))return printf("No\n"), void();
        for(int l = 1; l <= n; l++)
            for(int r = l; r <= n; r++){
                int v2 = 0;
                for(int i = l; i <= r; i++)v2 ^= a[i];
                if(l == 1 && r == n)continue;
                if((v2 == b[1]) || (v2 == b[2])){
                    if(v2 == b[1]){
                        memset(col, 0, sizeof col);
                        for(int i = l; i <= r; i++)col[i] = 1;
                    }
                    else{
                        memset(col, 1, sizeof col);
                        for(int i = l; i <= r; i++)col[i] = 0;
                    }
                    // for(int i = 1; i <= n; i++)cerr<<col[i]<<' ';
                    // cerr<<endl;
                    int len = n;p = 0;
                    bool flg = 1;
                    while(flg){
                        // cerr<<len<<endl;
                        flg = 0;
                        while(col[len] == col[len - 1]){
                            stk[++p] = 2;
                            do2(len);len--;
                            flg = 1;
                        }
                        if(col[1] == col[2]){
                            stk[++p] = 1;
                            do1(len);len--;
                            flg = 1;
                        }
                    }
                    if(len == 2 && col[1] == 1){
                        printf("Yes\n");
                        for(int i = 1; i <= p; i++)printf("%lld ", stk[i]);
                        printf("\n");
                        return;
                    }
                }
            }
        for(int l = 1; l <= n; l++)
            for(int r = l; r <= n; r++){
                int v2 = 0;
                for(int i = l; i <= r; i++)v2 ^= a[i];
                if(l == 1 && r == n)continue;
                if((v2 == b[1]) || (v2 == b[2])){
                    if(v2 == b[1]){
                        memset(col, 0, sizeof col);
                        for(int i = l; i <= r; i++)col[i] = 1;
                    }
                    else{
                        memset(col, 1, sizeof col);
                        for(int i = l; i <= r; i++)col[i] = 0;
                    }
                    // for(int i = 1; i <= n; i++)cerr<<col[i]<<' ';
                    // cerr<<endl;
                    int len = n;p = 0;
                    bool flg = 1;
                    while(flg){
                        // cerr<<len<<endl;
                        flg = 0;
                        while(col[1] == col[2]){
                            stk[++p] = 1;
                            do1(len);len--;
                            flg = 1;
                        }
                        if(col[len] == col[len - 1]){
                            stk[++p] = 2;
                            do2(len);len--;
                            flg = 1;
                        }
                        
                    }
                    if(len == 2 && col[1] == 1){
                        printf("Yes\n");
                        for(int i = 1; i <= p; i++)printf("%lld ", stk[i]);
                        printf("\n");
                        return;
                    }
                }
            }
        printf("No\n");
        return; 
    }
    int U = (1 << (n - m)) - 1;
    for(int S = 0; S <= U; S++){
        if(chk(S)){
            printf("Yes\n");
            for(int i = 1; i <= n - m; i++)
                printf("%lld ", (((S >> (i - 1)) & 1)) + 1);
            printf("\n");
            return;
        }
    }
    printf("No\n");
}

main(){
    // for(int i = 0; i <= 7; i++)vvs[1 << i] = 1;
    freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    int sid, T;cin >> sid >> T;
    while(T--)solve();
}