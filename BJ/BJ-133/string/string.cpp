#include<bits/stdc++.h>
using namespace std;

int c;
int n,k;
string s;
bool ch(int x,int l){
    for(int i = 0;i+s.size()-1 < l;i++){
        bool fl = 1;
        for(int j = i;j <= i+s.size()-1;j++){
            if(((x>>j)&1) != s[j-i]-'0'){
                fl = 0;
                break;
            }
        }
        if(fl){
            return 1;
        }
    }
    return 0;
}
bool is(int x,int l){
    for(int i = 0;i < min(l,(int)s.size());i++){
        if(((x>>i)&1) != s[i]-'0'){
            return (((x>>i)&1) < s[i]-'0');
        }
    }
    return l<s.size();
}
const int N = 205,M = 2005;
int dp[M];
int fr[M];
int f[M][N];
int b[M][N];
void sol(){
    cin >> n >> k >> s;
    if(c <= 3){
        for(int l = 1;l <= 15;l++){
            for(int i = 0;i < (1<<l);i++){
                if(!ch(i,l)){
                    continue;
                }
                int an = 0;
                for(int j = 0;j < l;j++){
                    for(int k = j;k < l;k++){
                        if(is((i>>j)&((1<<k-j+1)-1),k-j+1)){
                            an++;
                        }
                    }
                }
                if(an == k){
                    for(int w = 0;w < l;w++){
                        cout << ((i>>w)&1);
                    }
                    cout << endl;
                    return;
                }
            }
        }
        cout << "Impossible" << endl;
        return;
    }
    if(c <= 6){
        if(n*(n+1)/2-1 > k || n == 1){
            cout << "Impossible" << endl;
            return;
        }
        memset(dp,0x3f,sizeof(dp));
        memset(fr,0x3f,sizeof(fr));
        for(int i = n;i <= k;i++){
            if((n*(n+1)/2-1)+(i-n)*(n-1) <= k){
                dp[(n*(n+1)/2-1)+(i-n)*(n-1)] = i;
                fr[(n*(n+1)/2-1)+(i-n)*(n-1)] = 0;
            }
        }
        for(int i = 1;i <= k;i++){
            if(dp[i] > 1e9){
                continue;
            }
            for(int j = 1;j < n;j++){
                if(i+j*(j+1)/2 <= k && dp[i+j*(j+1)/2] > dp[i]+j+1){
                    dp[i+j*(j+1)/2] = dp[i]+j+1;
                    fr[i+j*(j+1)/2] = i;
                }
            }
            for(int j = n;j <= k;j++){
                if(i+(n*(n+1)/2-1)+(j-n)*(n-1) <= k && dp[i+(n*(n+1)/2-1)+(j-n)*(n-1)] > dp[i]+j+1){
                    dp[i+(n*(n+1)/2-1)+(j-n)*(n-1)] = dp[i]+j+1;
                    fr[i+(n*(n+1)/2-1)+(j-n)*(n-1)] = i;
                }
            }
        }
        if(dp[k] > 1e9){
            cout << "Impossible" << endl;
            return;
        }
        while(k){
            if(fr[k] == 0){
                for(int i = 1;i <= dp[k];i++){
                    cout << 0;
                }
                k = fr[k];
                continue;
            }
            for(int i = 1;i <= dp[k]-dp[fr[k]]-1;i++){
                cout << 0;
            }
            cout << 1;
            k = fr[k];
        }
        cout << endl;
        return;
    }
    if(c <= 9){
        return;
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int t;
    cin >> c >> t;
    while(t--){
        sol();
    }
}
