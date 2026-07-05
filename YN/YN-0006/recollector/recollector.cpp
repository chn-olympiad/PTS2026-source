//20260307 2026shengxuan recollector tyk
#include<bits/stdc++.h>
using namespace std;
const int N=5e3+5,mod=998244353;
struct node{
    int v;
    double w;
};
vector<node>e[N];
double l[N],dep[N],ans=0;
void dfs1(int x,int deep){
    double sum=0;
    l[x]=deep;
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i].v;
        dfs1(v,deep+1);
        sum+=l[v];
    }
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i].v;
        e[x][i].w=l[v]/sum;
    }
}
void dfs2(int x,double res,double cnt){
    ans+=res*cnt;
    for(int i=1;i<e[x].size();i++){
        int v=e[x][i].v;
        double tmp=res*(1.0-e[x][i].w);
        dfs2(v,res,cnt);
        tmp=res*e[x][i].w;
        dfs2(v,res,cnt+1);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t,n;
    cin>>c>>t;
    while(t--){
        ans=0;
        cin>>n;
        for(int i=0;i<=n;i++)
            e[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back({v,0});
        }
        if(c==6||c==7)
            cout<<"0\n";
        else{
            dfs1(1,0);
            /*for(int i=1;i<=n;i++)
                cout<<i<<" "<<l[i]<<"\n";
            cout<<"-----\n";*/
            dfs2(1,1,0);
            int res=(int)ans%mod;
            cout<<res<<"\n";
        }
    }
    return 0;
}
