#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 210, K = 3010;
int n, k, a[N], b[N], f[K], fr[K], cnt0s, dp[K][N][2];
struct Node{
    int frk, frn, frop;
}fr1[K][N][2];

string s;

void bf(){
    for(int len = 0; len <= 15; len++){
    for(int i = 0; i < (1<<len); i++){
        for(int j = 1; j <= len; j++){
            b[j] = ((i>>(j-1))&1);
        }
        int ak = 0;
        bool flag = false;
        for(int l = 1; l <= len; l++){
            for(int r = l; r <= min(len,l+n-1); r++){
                if(a[r-l+1] == b[r]){
                    if(r-l+1 < n) ++ak;
                    else {flag = 1;break;}
                }
                if(a[r-l+1] < b[r]){
                    break;
                }
                if(a[r-l+1] > b[r]){
                    ak += 1+len-r;
                    break;
                }
            }
        }
        if(ak == k && flag){
            for(int j = 1; j <= len; j++){
                cout << b[j];
            }
            cout<<"\n";
            return;
        }
    }
}
    cout << "Impossible\n";
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c, t;
    cin >> c >> t;
    while(t--){
        cin >> n >> k;
        cin >> s;
        for(int i = 1; i <= n; i++)
            a[i] = s[i-1]-'0';
        if(c <= 3){
            bf();
            continue;
        }
        if(c <= 6){
            memset(f,0x3f,sizeof(f));
            f[0] = 0;
            for(int i = 1; i < n; i++){
                int w = i*(i+1)/2;
                for(int j = w; j <= k; j++){
                    if(f[j] > f[j-w]+i+1){
                        fr[j] = j-w;
                        f[j] = f[j-w]+1+i;
                    }
                }
            }
            for(int j = n-1; j <= k; j++){
                if(f[j] > f[j-(n-1)]+1){
                    fr[j] = (j-(n-1));
                    f[j] = f[j-(n-1)]+1;
                }
            }
            int st = n-1;
            k -= (n*(n+1)/2-1);
            if(k < 0){
                cout << "Impossible\n";
                continue;
            }
            cnt0s = n;
            for(int i = k; i; i = fr[i]){
                if(i-fr[i] == (n-1)){
                    cnt0s++;
                } else {
                    int w = i-fr[i];
                    for(int j = 1; j*(j+1)/2 <= w; j++){
                        cout << 0;
                    }
                    cout<<1;
                }
            }
            for(int i = 1; i <= cnt0s; i++) cout << 0;
            cout<<"\n";

            continue;
        }
    }
}