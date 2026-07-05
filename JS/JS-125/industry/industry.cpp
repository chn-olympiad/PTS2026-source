#include<bits/stdc++.h>
using namespace std;
int c,n,px,qx,m;
vector<int>g[100005];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>n;
    if(c==1){
        for(int i=0;i<n-1;i++){
            int u,v;
            cin>>u>>v;
            if(i==0){
                px=u;
                qx=v;
            }
            if(i==1){
                if(u==px||v==px)qx=px;
                else px=qx;
            }
            g[u].push_back(v);
            g[v].push_back(u);
        }
        cin>>m;
        for(int i=0;i<m;i++){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0){
                if(s==t)cout<<1<<'\n';
                else if(s==px)cout<<(r>=2)<<'\n';
                else{
                    if(t==px)cout<<(r>=2)<<'\n';
                    else cout<<(r>=3)<<'\n';
                }
            }
            else if(ox==1&&oy==0){
                int ans=1;
                if(s==t)cout<<ans<<'\n';
                else if(s==qx){
                    ans+=(r>=2);
                    cout<<ans<<'\n';
                }
                else if(t==qx){
                    ans+=(r>=2);
                    cout<<ans<<'\n';
                } 
                else{
                    ans+=(r>=2);
                    ans+=(r>=3);
                    cout<<ans<<'\n';
                }
            }
            else if(ox==0&&oy==1){
                int ans=1;
                if(s==t)cout<<1<<'\n';
                else if(s==qx){
                    ans+=(r>=2);
                    cout<<ans<<'\n';
                }
                else if(t==qx){
                    ans+=(r>=2);
                    cout<<ans<<'\n';
                }
                else{
                    ans+=(r>=2);
                    ans+=(r>=3);
                    cout<<ans<<'\n';
                }
            }
            else{
                int ans=1;
                if(s==t)cout<<1<<'\n';
                else if(s==qx){
                    ans+=(r>=2);
                    cout<<ans*2<<'\n';
                }
                else if(t==qx){
                    ans+=(r>=2);
                    cout<<ans*2<<'\n';
                }
                else{
                    ans=3;
                    ans+=(r>=2);
                    ans+=(r>=2);
                    ans+=(r>=2);
                    ans+=(r>=3);
                    ans+=(r>=3);
                    ans+=(r>=2);
                    cout<<ans<<'\n';
                }
            }
        }
        return 0;
    }
    return 0;
}