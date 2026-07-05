#include <bits/stdc++.h>
using namespace std;
const int N=100020;
int cnt[N],anc[N][20],dep[N],siz[N];
vector <int> vt[N];
void dfs(int x,int fa){
    int mx=0;
    anc[x][0]=fa;siz[x]=1;
    for(int i=1;i<=18;i++) anc[x][i]=anc[anc[x][i-1]][i-1];
    for(int i:vt[x]){
        if(i==fa) continue;
        dep[i]=dep[x]+1,dfs(i,x);siz[x]+=siz[i];
    }
}
int LCA(int u,int v){
    if(dep[u]<dep[v]) swap(u,v);
    for(int i=18;i>=0;i--){
        int to=anc[u][i];
        if(dep[to]>=dep[v]) u=to;
    }
    for(int i=18;i>=0;i--){
        int tou=anc[u][i],tov=anc[v][i];
        if(tou!=tov) u=tou,v=tov;
    }
    if(u==v) return u;
    return anc[u][0];
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int id,n,x,m,u,v;
    cin>>id>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        vt[u].push_back(v);
        vt[v].push_back(u);
        if(vt[u].size()>1) x=u;
        if(vt[v].size()>1) x=v;
    }
    dep[1]=1;dfs(1,0);//cout<<LCA(3,5)<<" ";
    cin>>m;
    while(m--){
        int s,t,r;bool ox,oy;
        cin>>s>>t>>ox>>oy>>r;
        if(id==2){
            if(!ox&&!oy){
                if(s==t) cout<<1<<"\n";
                else cout<<0<<"\n";
            }else if(ox&&oy){
                int w=LCA(s,t),len=dep[s]+dep[t]-dep[w]*2+1;
                cout<<len<<"\n";
            }else cout<<1<<"\n";
            continue;
        }
        int len;
        if(s==t) len=1;
        else if(s==x||t==x) len=2;
        else len=3;
        if(!ox&&!oy){
            if(r>=3) cout<<1<<"\n";
            else{
                if(r==2){
                    if(s!=x&&t!=x) cout<<"0\n";
                    else cout<<"1\n";
                }else{
                    if(s==t) cout<<"1\n";
                    else cout<<"0\n";
                }
            }
        }
        if(ox&&!oy){
            if(r>=3) cout<<len<<"\n";
            else{
                if(r==2) cout<<min(len,2)<<"\n";
                else cout<<1<<"\n";
            }
        }
        if(!ox&&oy){
            if(r>=3) cout<<len<<"\n";
            else{
                if(r==2) cout<<min(len,2)<<"\n";
                else cout<<1<<"\n";
            }
        }
        if(ox&&oy){
            if(r>=3) cout<<len*len<<"\n";
            else{
                if(r==2){
                    if(len<=2) cout<<len*len<<"\n";
                    else cout<<7<<"\n";
                }else cout<<len<<"\n";
            }
        }
    }
    return 0;
}
