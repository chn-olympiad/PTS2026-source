#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define inf 99999999999999999
#define zls rp++
#define xcy rp++
#define IOS ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
using namespace std;
struct node{
    int to,nx;
}p[400005];
int c,n,m,t=0,h[100005],cd[100005];
void add(int u,int v){
    p[++t].to=v;
    p[t].nx=h[u];
    h[u]=t;
}
int hs[100005],sz[100005],d[100005],fa[100005],tp[100005],pos[100005];
void dfs1(int x,int f){
    fa[x]=f;
    sz[x]=1;
    d[x]=d[f]+1;
    int op=0;
    for(int i=h[x];i;i=p[i].nx){
        int k=p[i].to;
        if(k==f)continue;
        dfs1(k,x);
        sz[x]+=sz[k];
        if(sz[k]>op){
            op=sz[k];
            hs[x]=k;
        }
    }
}
int cnt=0,len[100005];
void dfs2(int x,int top){
    tp[x]=top;
    len[++cnt]=x;
    pos[x]=cnt;
    if(hs[x])dfs2(hs[x],hs[x]);
    for(int i=h[x];i;i=p[i].nx){
        int k=p[i].to;
        if(k==fa[x])continue;
        dfs2(k,top);
    }
}
int lca(int x,int y){
    while(tp[x]!=tp[y]){
        if(d[tp[x]]>d[tp[y]])swap(x,y);
        y=fa[tp[y]];
    }
    return (d[x]<d[y]?x:y);
}
void work(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);add(v,u);
        cd[u]++;cd[v]++;
    }
    cin>>m;
    if(c<=1){
        int ct;
        for(int i=1;i<=n;i++){
            if(cd[i]>1){ct=i;break;}
        }
        for(int i=1;i<=m;i++){
            int st,ed,ox,oy,r;
            cin>>st>>ed>>ox>>oy>>r;
            if(ox==0){
                if(st==ct){
                    if(oy==0){
                        if(r>=2)cout<<1;
                        else cout<<(ed==ct?1:0);
                    }
                    else{
                        cout<<(r>=2?(ed==ct?1:2):1);
                    }
                }
                else{
                    if(oy==0){
                        if(ed==ct)cout<<(r>=2?1:0);
                        else cout<<(r>=3?1:0);
                    }
                    else if(ed==ct)cout<<(r>=2?2:1);
                         else cout<<(r>=3?3:r);
                }
            }
            else{
                if(st==ct){
                    if(oy==0){
                        cout<<(r>=2?(ed==ct?1:2):1);
                    }
                    else{
                        cout<<(ed==ct?1:(r>=2?4:2));
                    }
                }
                else{
                    if(oy==0){
                        if(ed==ct)cout<<(r>=2?2:1);
                        else cout<<(r>=3?3:r);
                    }
                    else if(ed==ct)cout<<(r>=2?4:2);
                         else cout<<(r>=3?9:(r==2?7:3));
                }
            }
            cout<<"\n";
        }
    }
    d[0]=-1;
    dfs1(1,0);
    dfs2(1,1);
    while(m--){
        int st,ed,ox,oy,r;
        cin>>st>>ed>>ox>>oy>>r;
        int op=lca(st,ed);
        int sl=d[st]-d[op]+d[ed]-d[op];
        if(ox==oy&&ox==0)cout<<(r>=sl?1:0);
        else if(ox+oy==1)cout<<r;
        else cout<<r*r;
        cout<<"\n";
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    IOS;
    cin>>c;
    work();
    return 0;
}
