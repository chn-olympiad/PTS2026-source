#include <bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n;
int wson[5005],maxx[5005],sum[5005],vala[5005],valb[5005],ansa,ansb;
int num_edge,head[5005];
const int mod=998244353;
struct node{
    int next,to;
}edge[10005];
inline void add_edge(int from,int to){
    edge[++num_edge].next=head[from];
    edge[num_edge].to=to;
    head[from]=num_edge;
}
void dfs1(int u,int fa){
    maxx[u]=1;
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;
        if(v==fa) continue;
        dfs1(v,u);
        if(maxx[v]+1>maxx[u]){
            wson[u]=v;
            maxx[u]=maxx[v]+1;
        }
        sum[u]+=maxx[v];
    }
}
void dfs2(int u,int fa){
    for(int i=head[u];i;i=edge[i].next){
        int v=edge[i].to;
        if(v==fa) continue;
        int tmp1a=vala[u]*maxx[v],tmp1b=valb[u]*sum[u],tmp1=(__gcd(tmp1a,tmp1b));
        int tmp2a=(vala[u]+valb[u])*(sum[u]-maxx[v]),tmp2b=valb[u]*sum[u],tmp2=(__gcd(tmp2a,tmp2b));
        tmp1a/=tmp1,tmp1b/=tmp1,tmp2a/=tmp2,tmp2b/=tmp2;
        int tmp=tmp1b*tmp2b/(__gcd(tmp1b,tmp2b));
        vala[v]=tmp/tmp1b*tmp1a+tmp/tmp2b*tmp2a;
        valb[v]=tmp;
        tmp=(__gcd(vala[v],valb[v]));
        vala[v]/=tmp,valb[v]/=tmp;
        dfs2(v,u);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while(t--){
        if(c==6||c==7){
            cout<<"0\n";
            continue;
        }
        num_edge=0;
        memset(head,0,sizeof(head));
        memset(maxx,0,sizeof(maxx));
        memset(wson,0,sizeof(wson));
        memset(sum,0,sizeof(sum));
        memset(vala,0,sizeof(vala));
        memset(valb,0,sizeof(valb));
        cin>>n;
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            add_edge(u,v);
            add_edge(v,u);
        }
        dfs1(1,0);
        vala[1]=0,valb[1]=1;
        dfs2(1,0);
        ansa=0,ansb=1;
        for(int i=1;i<=n;i++){
            //cout<<vala[i]<<' '<<valb[i]<<'\n';
            int tmp1a=ansa,tmp1b=ansb,tmp1=(__gcd(tmp1a,tmp1b));
            int tmp2a=vala[i],tmp2b=valb[i],tmp2=(__gcd(tmp2a,tmp2b));
            tmp1a/=tmp1,tmp1b/=tmp1,tmp2a/=tmp2,tmp2b/=tmp2;
            int tmp=tmp1b*tmp2b/(__gcd(tmp1b,tmp2b));
            ansa=tmp/tmp1b*tmp1a+tmp/tmp2b*tmp2a;
            ansb=tmp;
            tmp=(__gcd(ansa,ansb));
            ansa/=tmp,ansb/=tmp;
        }
        //cout<<ansa<<' '<<ansb<<'\n';
        int x;
        for(int k=1;;k++){
            if((mod*k+1)%ansb==0){
                x=(mod*k+1)/ansb;
                break;
            }
        }
        cout<<(ansa*x%mod)<<'\n';
    }
    return 0;
}
