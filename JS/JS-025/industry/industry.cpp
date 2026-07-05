//this is the real goodbye forever!
#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ms0(a) memset(a,0,sizeof a)
#define msp(a) memset(a,0x3f,sizeof a)
#define msn(a) memset(a,-1,sizeof a)
#define msd(a) memset(a,0xcf,sizeof a)
#define mc(a,b) memcpy(a,b,sizeof a)
int Case=1,Cs;
const int mod=1e9+7;
const int inf=2147483647;
const int N=1e5+17,M=1e5+17;
template<class t>inline void cmax(t&a,t b){a=a<b?b:a;}
template<class t>inline void cmin(t&a,t b){a=a<b?a:b;}

int n,q,u,v;
int cnt[N];
vector<int> e[N];
int s,t,os,ot,r,rt;
bool ask(int x,int y,int r){
    if(x==rt){
        if(y==rt) return 1<=r;
        return 2<=r;
    }
    if(y==rt) return 2<=r;
    if(x==y) return 1<=r;
    return 3<=r;
}
vector<int> son[N];
int op[100][100];
int func(int a,int b){
    if(op[a][b]!=-1) return op[a][b];
    for(int i=0;i<min(son[a].size(),son[b].size());i++){
        int tmp=func(son[a][i],son[b][i]);
        if(tmp==1) return op[a][b]=1;
        if(tmp==2) return op[a][b]=2;
    }
    if(son[a].size()<son[b].size()) return op[a][b]=1;
    if(son[a].size()>son[b].size()) return op[a][b]=2;
    return op[a][b]=0;
}
void dfs(int x,int p){
    son[x].clear();
    for(int i:e[x]){
        if(i==p) continue;
        dfs(i,x);
        for(int j:son[i]) son[x].push_back(j);
        son[x].push_back(i);
    }
    sort(son[x].begin(),son[x].end(),[](int a,int b){return func(a,b)==2;});
}
int fa[N],dep[N],sum[N],ans0;
void dfs2(int x,int p){
    fa[x]=p,dep[x]=dep[p]+1;
    for(int i:e[x]) if(i!=p) dfs2(i,x);
}
inline void add(int x){sum[x]++,ans0+=(sum[x]==2);}
inline void add(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) add(x),x=fa[x];
    while(x!=y) add(x),add(y),x=fa[x],y=fa[y];
    add(x);
}
inline void del(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    while(dep[x]>dep[y]) sum[x]--,x=fa[x];
    while(x!=y) sum[x]--,sum[y]--,x=fa[x],y=fa[y];
    sum[x]--;
}

void Main(){
    cin>>n;
    if(Cs<=1){
        for(int i=1;i<n;i++) cin>>u>>v,cnt[u]++,cnt[v]++;
        rt=1;
        for(int i=1;i<=n;i++) if(cnt[i]>=2) rt=i;
        cin>>q;
        for(int i=1;i<=q;i++){
            cin>>s>>t>>os>>ot>>r;
            vector<int> qs,qt,chn;
            if(s==t) chn={s};
            else{
                if(s==rt||t==rt) chn={s,t};
                else chn={s,rt,t};
            }
            if(os==0) qs={s};else qs=chn;
            if(ot==0) qt={t};else qt=chn;
            int ans=0;
            for(int j:qs) for(int k:qt) ans+=ask(j,k,r);
            cout<<ans<<endl;
        }
    }else if(Cs<=2){
        for(int i=1;i<n;i++) cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
        dfs2(1,0);
        cin>>q;
        for(int i=1;i<=q;i++){
            cin>>s>>t>>os>>ot>>r;
            if(os) add(s,t);else add(s,s);
            if(ot) add(s,t);else add(t,t);
            cout<<ans0<<endl;ans0=0;
            if(os) del(s,t);else del(s,s);
            if(ot) del(s,t);else del(t,t);
        }
    }else{
        for(int i=1;i<n;i++) cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
        cin>>q;
        for(int i=1;i<=q;i++){
            cin>>s>>t>>os>>ot>>r;
            for(int j=1;j<=n;j++) for(int k=1;k<=n;k++) op[j][k]=-1;
            dfs(s,0);
            int du=1;
            // for(int j:son[s]) cout<<j<<endl;
            for(int j=1;j<=n;j++) du+=(func(j,t)==2);
            cout<<(du<=r)<<endl;
        }
    }
    return;
    cerr<<"Hello World"<<endl;
}
string RdFile="industry";
signed main(){
    freopen((RdFile+".in").c_str(),"r",stdin);
    freopen((RdFile+".out").c_str(),"w",stdout);
    cin>>Cs;
    while(Case--) Main();
    return 0;
}
//anything wanna say?
//no.