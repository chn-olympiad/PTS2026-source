#include<bits/stdc++.h>
using namespace std;
const int MAXN=3e3+10;
int a[MAXN],b[MAXN],n,m,c[MAXN],op,ans[MAXN];
namespace sub1{
    void dfs(int now){
        if(now==n-m+1){
            deque<int>dq;
            for(int i=1;i<=n;i++) dq.push_back(a[i]);
            for(int i=1;i<=n-m;i++){
                if(c[i]==1){
                    int tp=dq.front();dq.pop_front();
                    int tp2=dq.front();dq.pop_front();
                    dq.push_back(tp^tp2);
                }
                else{
                    int tp=dq.back();dq.pop_back();
                    int tp2=dq.back();dq.pop_back();
                    dq.push_front(tp^tp2);
                }
            }
            for(int i=1;i<=m;i++){
                int tp=dq.front();dq.pop_front();
                if(tp!=b[i]) return ;
            }op=1;
            for(int i=1;i<=n-m;i++) ans[i]=c[i];
            return ;
        }
        c[now]=1;dfs(now+1);
        c[now]=2;dfs(now+1);
    }
    void main(){
        op=0;dfs(1);
        if(op){
            cout<<"Yes"<<'\n';
            for(int i=1;i<=n-m;i++) cout<<ans[i]<<' ';cout<<'\n';
        }
        else cout<<"No"<<'\n';
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL),cout.tie(NULL);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c<=2) sub1::main();
        else if(c<=3){
            int x=0;
            for(int i=1;i<=n;i++) x^=a[i];
            if(x==b[1]){
                cout<<"Yes"<<'\n';
                for(int i=1;i<n;i++) cout<<1<<' ';cout<<'\n';
            }else cout<<"No"<<'\n';
        }
    }
    return 0;
}