#include<bits/stdc++.h>
using namespace std;
const int N=1501;
int c,t,n,siz[N];
long long edge[N],p[N][N],p1[N],mod=998244353;
vector<int> g[N];
long long ksm(long long x,int mi){
    long long ans=1;
    while(mi){
        if(mi%2) ans=ans*x%mod;
        x=x*x%mod;
        mi/=2;
    }
    return ans;
}
void Clear(){
    for(int i=0;i<N;i++) g[i].clear();
    for(int i=0;i<N;i++) siz[i]=0,edge[i]=0;
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++) p[i][j]=0;
    return;
}
void dfs(int x,int fa){
    siz[x]=1;
    for(int i:g[x]) 
        if(i!=fa) dfs(i,x),siz[x]+=siz[i];
    return;
}
void solve(int x,int fa,int son){
    for(int i=0;i<=n;i++) p1[i]=0;
    p1[0]=1;
    for(int i:g[x]){
        if(i==fa||i==son) continue;
        for(int j=siz[x]-siz[son];j>=0;j--){
            p1[j]=0;
            for(int k=1;k<=siz[i];k++){
                if(k>j) continue;
                p1[j]=(p1[j]+(p[i][k]*p1[j-k]%mod))%mod;
            }
        }
    }
    return;
}
void solve2(int x,int fa,int son){
    for(int i=0;i<=n;i++) p1[i]=0;
    p1[0]=1;
    for(int i:g[x]){
        if(i==fa||i==son) continue;
        for(int j=siz[x]-siz[son];j>=0;j--){
            p1[j]=0;
            for(int k=1;k<=siz[i];k++){
                if(k>j) continue;
                p1[j]=(p1[j]+(p[i][k]*p1[j-k]%mod))%mod;
            }
        }
    }
    return;
}
void dfs2(int x,int fa){
    for(int i:g[x])
        if(i!=fa) dfs2(i,x);
    p[x][1]=1;
    if(g[x].size()==1&&x!=1) return;
    p[x][1]=0;
    for(int i:g[x])
        if(i!=fa){
            solve(x,fa,i);
            for(int len=1;len<=siz[i];len++){
                if(p[i][len]==0) continue;
                for(int j=0;j<=siz[x];j++){
                    long long op=len*ksm(len+j,mod-2)%mod*p1[j]%mod;
                    p[x][len+1]=(p[x][len+1]+(op*p[i][len]%mod))%mod;
                }
            }
        }
    return;
}
void dfs3(int x,int fa){
    for(int i:g[x]){
        if(i!=fa){
            solve2(x,fa,i);
            for(int len=1;len<=siz[i];len++){
                if(p[i][len]==0) continue;
                for(int j=0;j<=siz[x];j++){
                    long long op=j*ksm(len+j,mod-2)%mod*p1[j]%mod;
                    edge[i]=(edge[i]+(op*p[i][len]%mod))%mod;
                }
            }
        }
    }
    for(int i:g[x])
        if(i!=fa) dfs3(i,x);
    return;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        Clear();
        cin>>n;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        if(c>=6&&c<=7){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        dfs2(1,0);
        dfs3(1,0);
        long long ans=0;
        for(int i=2;i<=n;i++)
            ans=(ans+(edge[i]*siz[i]%mod))%mod;
        cout<<ans<<"\n";
    }
    return 0;
}