#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,k,ok;
string s,a;
int check(int l){
    for(int i = 0;i+n-1<l;i++){
        int f;
        f = 1;
        for(int j = 0;j<n;j++){
            if(s[j]!=a[i+j]){
                f = 0;
                break;
            }
        }
        if(f){
            return 1;
        }
    }
    return 0;
}
int num(int l){
    int ans;
    ans = 0;
    for(int i = 0;i<l;i++){
        for(int j = 0;i+j<l && j<s.size();j++){
            if(a[i+j]<s[j]){
                ans = ans+l-1-(i+j-1);
                break;
            }else if(a[i+j]>s[j]){
                break;
            }else{
                if(j!=s.size()-1){
                    ans++;
                }
            }
        }
    }
    return ans;
}
void dfs(int now){
    int x;
    x = num(now);
    if(x>k){
        return;
    }
    if(x == k && check(now)){
        for(int i = 0;i<now;i++){
            cout<<a[i];
        }
        cout<<"\n";
        ok = 1;
        return;
    }
    if(now>=15){
        return;
    }
    a[now] = '0';
    dfs(now+1);
    if(ok){
        return;
    }
    a[now] = '1';
    dfs(now+1);
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k>>s;
        ok = 0;
        a = "";
        dfs(0);
        if(!ok){
            cout<<"Impossible\n";
        }
    }
    return 0;
}
