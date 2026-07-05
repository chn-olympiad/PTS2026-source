#include <bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=200020;
int n,m,c,cnt,ans;
int a[N],b[N];
int f[N];
bool stop=0;
void dfs(string s){
    if(stop)return;
    if(s.size()==n-m){
        for(int i=1;i<=n;i++){
            f[i+10000]=a[i];
        }
        int l=10001,r=l+n-1;
        for(int i=0;i<s.size();i++){
            if(s[i]=='1'){
                f[++r]=f[l]^f[l+1];
                l+=2;
            }else{
                f[--l]=f[r]^f[r-1];
                r-=2;
            }
        }
        for(int i=l;i<=r;i++){
            if(f[i]!=b[i-l+1]){
                return;
            }
        }
        cout<<"Yes"<<endl;
        for(int i=0;i<s.size();i++){
            cout<<s[i]<<" ";
        }
        cout<<endl;
        stop=1;
        return;
    }
    dfs(s+"1");
    dfs(s+"2");
}
void solve(){
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    if(m==1){
        cnt=0;
        for(int i=1;i<=n;i++){
            cnt=cnt^a[i];
        }
        if(cnt==b[1]){
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++){
                cout<<1<<" ";
            }
            cout<<endl;
        }else{
            cout<<"No"<<endl;
        }
        return;
    }
    stop=0;
    dfs("");
    if(!stop){
        cout<<"No"<<endl;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t=1;
    cin>>c>>t;
    while(t--){
        solve();
    }
    return 0;
}
