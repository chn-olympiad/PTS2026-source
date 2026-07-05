#include<bits/stdc++.h>
using namespace std;
const int N = 2e2 + 3, M = 3e3 + 3;
int n, k, s[N];

namespace solve1{

    int get(){
        char x;cin >> x;
        while(!isdigit(x))cin >> x;
        return x - '0';
    }

    int t[N];
    bool cmp(int l, int r){
        for(int i = l; i <= r; i++){
            if(t[i] < s[i - l + 1])return 1;
            if(t[i] > s[i - l + 1])return 0;
        }
        return (r - l + 1) < n;
    }

    bool eq(int l, int r){
        for(int i = l; i <= r; i++)
            if(t[i] != s[i - l + 1])return 0;
        return 1;
    }

    bool chk(int S, int len){
        for(int i = 1; i <= len; i++)
            t[i] = ((S >> (i - 1)) & 1);
        int cnt = 0;bool flg = 0;
        for(int i = 1; i <= len; i++)
            for(int j = i; j <= len; j++){
                if(cmp(i, j))cnt++;
                if((j - i + 1 == n) && eq(i, j))flg = 1;
            }
        return flg && (cnt == k);
    }

    void main(){
        cin >> n >> k;
        for(int i = 1; i <= n; i++)
            s[i] = get();
        for(int i = n + 1; i < N; i++)s[i] = -1;
        for(int len = n; len <= 15; len++){
            int U = (1 << len) - 1;
            for(int S = 0; S <= U; S++){
                if(chk(S, len)){
                    for(int i = 1; i <= len; i++)
                        printf("%d", ((S >> (i - 1)) & 1));
                    printf("\n");
                    return;
                }
            }
        }
        printf("Impossible\n");
    }
}

namespace solve2{
    
    int get(){
        char x;cin >> x;
        while(!isdigit(x))cin >> x;
        return x - '0';
    }

    int f[M][M], w[M];

    void print(int len, int cnt){
        if(w[len] == cnt){
            for(int i = 1; i <= len; i++)printf("0");
            printf("\n");
            return;
        }
        for(int l1 = len - 1; l1; l1--){
            if(f[l1][cnt - w[len - l1 - 1]]){
                for(int i = 1; i <= len - l1 - 1; i++)printf("0");
                printf("1");
                return print(l1, cnt - w[len - l1 - 1]);
            }
        }
    }

    void main(){
        memset(f, 0, sizeof f), memset(w, 0, sizeof w);
        cin >> n >> k;
        for(int i = 1; i <= n; i++)
            s[i] = get();
        for(int i = 1; i < M; i++){
            for(int j = 1; j < n && j <= i; j++)
                w[i] += (i - j + 1);
        }
        if(w[n] > k)return printf("Impossible\n"), void();
        for(int i = n; i < M; i++)
            if(w[i] <= k)f[i][w[i]] = 1;
            // \ cerr<<i<<": "<<w[i]<<endl;
        // for(int i = 1; i <= 300; i++)
        // cerr<<w[i]<<' ';
        // cerr<<endl;
        for(int len = n; len < M; len++){
            for(int cnt = 0; cnt <= k; cnt++){
                if(f[len - 1][cnt])continue;
                for(int l1 = len - 1; l1 && !f[len][cnt]; l1--){
                    if(w[len - l1 - 1] > cnt)break;
                    f[len][cnt] |= f[l1][cnt - w[len - l1 - 1]];
                }
            }
            if(f[len][k] == 1){
                print(len, k);
                return;
            }
        }
        printf("Impossible\n");
    }
}

namespace solve3{

    int C2(int x){
        return (x - 1) * x / 2;
    }

    int calc(int l, int mid, int r){
        return C2(l + 1) + C2(r + n) + l * (mid + r) + (mid - n + 1) * (n - 1);
    }

    bool chk(int l, int mid, int r){
        return calc(l, mid, r) == k;
    }

    void print(int l, int mid, int r){
        for(int i = 1; i <= l; i++)printf("0");
        for(int i = 1; i <= mid; i++)printf("1");
        for(int i = 1; i <= r; i++)printf("0");
        printf("\n");
    }

    int get(){
        char x;cin >> x;
        while(!isdigit(x))cin >> x;
        return x - '0';
    }

    void main(){
        cin >> n >> k;
        // cerr<<calc(1, 10, 1)<<endl;
        for(int i = 1; i <= n; i++)
            s[i] = get();
        if(calc(0, n, 0) > k)return printf("Impossible\n"), void();
        for(int len = n; len < M; len++)
            for(int md = n; md <= len; md++)
                for(int l = 0; l + md <= len; l++)
                    if(chk(l, md, len - md - l))return print(l, md, len - md - l);
        printf("Impossible\n");
    }
}

main(){
    freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    int sid, T;
    cin >> sid >> T;
    if(sid <= 3)while(T--)solve1::main();
    if(sid > 3 && sid <= 6)while(T--)solve2::main();
    if(sid > 6 && sid <= 9)while(T--)solve3::main();
} 