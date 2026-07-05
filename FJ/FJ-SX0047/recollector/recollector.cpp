#include<bits/stdc++.h>
#define LL long long
#define vec vector<int>
#define sz(x) ((int)(x).size())
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
using namespace std;
const int N=5005,mod=998244353;
int id,T,n,f[N][N],g[N][N],sz[N],ans,I[N],up[N];
basic_string<int>E[N];
inline int md(int x){return x>=mod?x-mod:x;}
inline void ad(int &x,int y){(x+=y)>=mod&&(x-=mod);}
inline void ad(int &x,LL y){x=(x+y)%mod;}
vec A;int X;
void sol(int l,int r,vec p,vec q){
    if(l==r){
        int y=A[l];
        for(int i=1;i<=up[y];i++) for(int j=0;j<sz(p);j++){
            int np=1ll*i*I[i+j]%mod;
            ad(f[X][i+1],1ll*np*p[j]%mod*f[y][i]);
            ad(g[X][i+1],(1ll*f[y][i]*q[j]+1ll*p[j]*g[y][i])%mod*np);
        }
        return;
    }

    int M=(l+r)>>1;
    auto calc=[&](int pl,int pr){
        for(int i=pl;i<=pr;i++){
            int y=A[i];
            vec _p(up[y]+sz(p)),_q=_p;
            for(int j=1;j<=up[y];j++) for(int k=0;k<sz(p);k++){
                int np=1ll*f[y][j]*p[k]%mod;
                ad(_p[j+k],np);
                ad(_q[j+k],1ll*f[y][j]*q[k]+1ll*p[k]*g[y][j]+1ll*sz[y]*np);
            }
            swap(_p,p),swap(_q,q);
        }
    };

    vec P=p,Q=q;
    calc(l,M);sol(M+1,r,p,q);

    swap(p,P),swap(q,Q);
    calc(M+1,r);sol(l,M,p,q);
}


void dfs(int x,int fa){
    sz[x]=1;up[x]=1;
    if(fa&&sz(E[x])==1) return f[x][1]=1,void();

    vec S;

    for(int y:E[x]) if(y^fa) dfs(y,x),sz[x]+=sz[y],up[x]=max(up[x],up[y]+1),S.push_back(y);

    swap(A,S);X=x;
    sol(0,sz(A)-1,{1},{0});
}
int main()
{
    fr(recollector)
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);cin>>id>>T;
    I[1]=1;
    for(int i=2;i<=5000;i++) I[i]=mod-1ll*I[mod%i]*(mod/i)%mod;


    while(T--){
        cin>>n;ans=0;
        for(int i=1;i<=n;i++) E[i].clear();
        for(int i=0;i<=n;i++) fill_n(f[i],n+1,0),fill_n(g[i],n+1,0);
        for(int i=1,u,v;i<n;i++) cin>>u>>v,E[u]+=v,E[v]+=u;
        dfs(1,0);
        for(int i=1;i<=n;i++) ad(ans,g[1][i]);
        cout<<ans<<"\n";
    }
    
    return 0;
}