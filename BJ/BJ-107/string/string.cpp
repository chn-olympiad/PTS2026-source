#include <bits/stdc++.h>
using namespace std;
#define INF 1000000000
bool check1(string t,string s){
    int m = t.size(),n = s.size();
    for(int i = 0; i + n - 1 < m; i++){
        bool ok = 1;
        for(int j = 0; j < n; j++) if(t[i + j] != s[j]) ok = 0;
        if(ok) return true;
    }
    return false;
}
bool check2(string t,string s,int k){
    int m = t.size(),n = s.size(),cnt = 0;
    for(int l = 0; l < m; l++){
        for(int r = l; r < m; r++){
            for(int j = 0; j < n; j++){
                if(j + l > r){cnt++; break;}
                if(t[j+l] < s[j]){cnt++; break;}
                if(t[j+l] > s[j]){break;}
            }
        }
    }
    return (cnt == k);
}
void print0(int s){for(int i = 0; i < s; i++) printf("0");}
void print1(int s){for(int i = 0; i < s; i++) printf("1");}
int cal(int i,int n){
    if(i >= n) return (2*i-n+2)*(n-1)/2;
    else return i * (i + 1) / 2;
}
long long dp[10005];
int qian[10005];
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T; scanf("%d%d",&c,&T);
    if(c <= 3){
        while(T--){
            int n,k; scanf("%d%d",&n,&k);
            string s; cin >> s;
            bool ok = 0;
            for(int l = n; l <= 15; l++){
                for(int i = 0; i < (1 << l); i++){
                    string t = "";
                    for(int j = 0; j < l; j++){
                        if(i & (1 << j)) t = t + "1";
                        else t = t + "0";
                    }
                    if(!check1(t,s)) continue;
                    if(!check2(t,s,k)) continue;
                    cout << t << endl;
                    ok = 1; break;
                }
                if(ok) break;
            }
            if(!ok) printf("Impossible\n");
        }
    }
    if(c >= 4 && c <= 6){
        while(T--){
            int n,k; scanf("%d%d",&n,&k);
            string s; cin >> s;
            if(n == 1){
                if(k == 0) {printf("0\n");}
                else printf("Impossible\n");
                continue;
            }
            if(k < n * (n+1) / 2 - 1){ printf("Impossible\n"); continue;}
            for(int i = 0; i <= 2000; i++) dp[i] = INF;
            for(int i = 0; i <= 2000; i++) qian[i] = 0;
            for(int i = 0; cal(i,n) <= 2000; i++) dp[cal(i,n)] = i,qian[cal(i,n)] = i;
            for(int i = 0; i <= 2000; i++){
                for(int j = 0; cal(j,n) <= i; j++){
                    if(dp[i] > dp[i - cal(j,n)] + j + 1){
                        dp[i] = dp[i - cal(j,n)] + j + 1;
                        qian[i] = j;
                    }
                }
            }
            long long minn = INF;
            for(int qi = n; cal(qi,n) <= k; qi++){
                minn = min(minn,qi + dp[k - cal(qi,n)] + (k != cal(qi,n)));
            }
            for(int qi = n; cal(qi,n) <= k; qi++){
                if(qi + dp[k - cal(qi,n)] + (k != cal(qi,n)) == minn){
                    print0(qi); if(k != cal(qi,n)) print1(1);
                    for(int t = k - cal(qi,n); t; t = t - cal(qian[t],n)){print0(qian[t]); if(t != cal(qian[t],n)) print1(1);}
                    break;
                }
            }
            printf("\n");
        }
    }
    return 0;
}