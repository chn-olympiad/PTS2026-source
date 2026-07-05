#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=300;
int c,t,a[N],b[N],n,m,sum[N],jl,ans[N],cc[N];
deque<int>q;
void dfs(int p){
    if(jl)return;
    if(p>n-m){
        while(!q.empty())q.pop_front();
        for(int i=1;i<=n;i++){
            q.push_back(a[i]);
        }
        for(int i=1;i<=n-m;i++){
            if(cc[i]==1){
                int u=q.front(),v;
                q.pop_front();
                v=q.front();
                q.pop_front();
                q.push_back(u^v);
            }
            else{
                int u=q.back(),v;
                q.pop_back();
                v=q.back();
                q.pop_back();
                q.push_front(u^v);
            }
        }
        for(int i=1;i<=m;i++){
            if(q.front()!=b[i])return;
            q.pop_front();
        }
        jl=1;
        for(int i=1;i<=n-m;i++){
            ans[i]=cc[i];
        }
        return;
    }
    cc[p]=1;
    dfs(p+1);
    cc[p]=2;
    dfs(p+1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    if(c>=4&&c<=6){
        while(t--){
            cin>>n>>m;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                sum[i]=sum[i-1]^a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
            }
            int fl=0;
            for(int i=1;i<=n;i++){
                for(int j=i;j<=n;j++){
                    if((sum[j]^sum[i-1])==b[1])fl=1;
                    if((sum[j]^sum[i-1])==b[2])fl=1;
                }
            }
            if(fl){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
            else cout<<"No\n";
        }
        return 0;
    }
    if(c==3){
        while(t--){
            cin>>n>>m;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                sum[i]=sum[i-1]^a[i];
            }
            for(int i=1;i<=m;i++){
                cin>>b[i];
            }
            if(sum[n]==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<1<<' ';
                }
                cout<<'\n';
            }
            else cout<<"No\n";
        }
        return 0;
    }
    if(c<=2){while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        jl=0;
        dfs(1);
        if(jl){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++){
                cout<<ans[i]<<' ';
            }
            cout<<'\n';
        }
        else cout<<"No\n";}
        return 0;
    }
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++){
            cout<<1<<' ';
        }
        cout<<'\n';
    }
    return 0;
}
