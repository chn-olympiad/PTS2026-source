#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[259],b[259];
namespace AAA{
    void solve(){
        cin>>n>>m;int x=0;
        for(int i=1;i<=n;i++)cin>>a[i],x^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],x^=b[i];
        if(x){
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<1<<" ";
            cout<<"\n";
        }
    }
}
namespace BBB{
    deque<int> dq;
    bool chk(int X){
        while(!dq.empty())dq.pop_front();
        for(int i=1;i<=n;i++)dq.push_back(a[i]);
        for(int i=1;i<=n-m;i++){
            if(X&1){
                int x=dq.front();dq.pop_front();
                int y=dq.front();dq.pop_front();
                dq.push_back(x^y);
            }
            else{
                int x=dq.back();dq.pop_back();
                int y=dq.back();dq.pop_back();
                dq.push_front(x^y);
            }
            X>>=1;
        }
        for(int i=1;i<=m;i++){
            int x=dq.front();dq.pop_front();
            if(x!=b[i])return 0;
        }
        return 1;
    }
    void solve(){
        cin>>n>>m;int x=0;
        for(int i=1;i<=n;i++)cin>>a[i],x^=a[i];
        for(int i=1;i<=m;i++)cin>>b[i],x^=b[i];
        if(x){
            cout<<"No\n";return;
        }
        for(int i=0;i<(1<<n-m);i++){
            if(chk(i)){
                cout<<"Yes\n";
                for(int j=0;j<(n-m);j++){
                    if(i&1)cout<<1<<" ";
                    else cout<<2<<" ";
                    i>>=1;
                }
                cout<<"\n";
                return;
            }
        }
        cout<<"No\n";
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int C,T;cin>>C>>T;
    while(T--){
        if(C==3)AAA::solve();
        else if(C<=2)BBB::solve();
        else{
            AAA::solve();
        }
    }
    return 0;
}