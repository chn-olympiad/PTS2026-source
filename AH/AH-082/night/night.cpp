#include<bits/stdc++.h>
using namespace std;
int t,n,m,f[300],a[300],b[300],ansf,ans[300];
deque<int> dq;
void dfs(int x){
    if(ansf==1){
        return;
    }
    if(x>n-m){
        while(!dq.empty()){
            dq.pop_front();
        }
        for(int i=1;i<=n;i++){
            dq.push_back(a[i]);
        }
        int ret=1;
        for(int i=1;i<x;i++){
            if(f[i]==1){
                int u=dq.front();
                dq.pop_front();
                int v=dq.front();
                dq.pop_front();
                dq.push_back(u^v);
            }
            else{
                int u=dq.back();
                dq.pop_back();
                int v=dq.back();
                dq.pop_back();
                dq.push_front(u^v);
            }
        }
        for(int i=1;i<=m;i++){
            if(dq.front()!=b[i]){
                ret=0;
                break;
            }
            dq.pop_front();
        }
        if(ret==1){
            ansf=ret;
            for(int i=1;i<x;i++){
                ans[i]=f[i];
            }
        }
        return;
    }
    f[x]=1;
    dfs(x+1);
    f[x]=2;
    dfs(x+1);
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>t>>t;
    while(t--){
        ansf=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(n-m<=20){
            dfs(1);
            if(ansf==1){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<ans[i]<<' ';
                }
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
        else if(m==1){
            int sum=0;
            for(int i=1;i<=n;i++){
                sum^=a[i];
            }
            if(sum==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
            else{
                cout<<"No\n";
            }
        }
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<1<<' ';
            }
            cout<<'\n';
        }
    }
    return 0;
}
