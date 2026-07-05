#include<bits/stdc++.h>
#define ll long long
using namespace std;
int c,t,n,k,f[3005],sum;
string s,ans,ans2;
bool flag;
void check(string ans){
    if(flag)return;
    string p;
    int cnt=0;
    for(int i=1;ans[i];i++){
        for(int j=i;ans[j];j++){
            p = "";
            for(int k=i;k<=j;k++) p += ans[k];
            if(p < s)cnt++;
        }
    }
    if(cnt == k){
        flag = 1;
        for(int i=1;ans[i];i++)cout << ans[i];
        cout << "\n";
        return;
    }
}
void dfs(int k,int step,string ans = " "){
    if(step > k){
        check(ans);
        return;
    }
    if(flag)return;
    dfs(k,step+1,ans+"0");
    dfs(k,step+1,ans+"1");
}
void solve(){
    flag = 0;
    for(int i=1;i<=15;i++){
        if(!flag)dfs(i,1);
    }
    if(!flag)cout << "Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> t;
    for(int i=1;i<=t;i++){
        cin >> n >> k;
        cin >> s;
        if(c <= 3) solve();
        else if(c <= 6){
            for(int i=1;i<=3000;i++) f[i] = min(i,n-1);
            for(int i=1;i<=n;i++) sum += f[i];
            if(sum > k){
                cout << "Impossible\n";
                continue;
            }
            ans = ans2 = "";
            while(1){
                for(int i=1;f[i]<=k;i++){
                    ans += "0";
                    k -= f[i];
                }
                if(!k)break;
                ans += "1";
            }
            cout << ans << "\n";
        }
        else cout << "Impossible\n";
    }
    return 0;
}