#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,m,a[255],b[255];
int opt[255],ok;
deque<int> c;
void dfs(int t){
    if(ok)return ;
    if(t==n-m+1){
        c.clear();
        for(int i=1;i<=n;i++){
            c.push_back(a[i]);
        }
        for(int i=1;i<=n-m;i++){
            int t1,t2;
            if(opt[i]==1){
                t1=c.front();
                c.pop_front();
                t2=c.front();
                c.pop_front();
                c.push_back(t1^t2);
            }else{
                t1=c.back();
                c.pop_back();
                t2=c.back();
                c.pop_back();
                c.push_front(t1^t2);
            }
        }
        for(int i=1;i<=m;i++){
            if(c.front()!=b[i])return ;
            c.pop_front();
        }
        ok=1;
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)cout<<opt[i]<<" ";
        cout<<endl;
        return ;
    }
    opt[t]=1;
    dfs(t+1);
    opt[t]=2;
    dfs(t+1);
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>C>>T;
    while(T--){
        ok=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            cin>>b[i];
        }
        if(C<=2){
            dfs(1);
            if(!ok)cout<<"No"<<endl;
        }else if(C==3){
            for(int i=2;i<=n;i++){
                a[i]^=a[i-1];
            }
            if(a[n]==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;i++)cout<<"1 ";
                cout<<endl;
            }else cout<<"No"<<endl;
        }
    }
    return 0;
}
