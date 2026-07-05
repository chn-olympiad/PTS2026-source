#include <bits/stdc++.h>
using namespace std;
int read(){
    int xx=0,ff=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if(ch=='-') ff=-1;
        ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        xx=xx*10+(ch-'0');
        ch=getchar();
    }
    return xx*ff;
}
void write(int xx){
    if(xx<0){
        putchar('-');
        xx=-xx;
    }
    if(xx>=10) write(xx/10);
    putchar(xx%10+'0');
}
const int N=5000,mod=998244353;
inline int jia(const int A,const int B){return A+B<mod?A+B:A+B-mod;}
inline int jin(const int A,const int B){return A-B<0?A-B+mod:A-B;}
inline void add(int &A,const int B){A=jia(A,B);}
inline void mns(int &A,const int B){A=jin(A,B);}
int cc,Te,inv[N+5],n,ans,tmp[N+5];
int sz[N+5],f[N+5][N+5],pf[N+5][N+5],sf[N+5][N+5],dw[N+5],da[N+5],db[N+5];
vector<int> G[N+5];
void cle(){
    for(int i=0;i<=n;++i){
        G[i].clear(); G[i].shrink_to_fit();
        sz[i]=dw[i]=da[i]=db[i]=tmp[i]=0;
        for(int j=0;j<=n;++j){
            f[i][j]=pf[i][j]=sf[i][j]=0;
        }
    }
    ans=0;
}
void dfs(int u,int fa){
    sz[u]=1;
    if(u!=1 && ((int)(G[u].size()))==1){
        dw[u]=1;
        f[u][1]=1;
        return;
    }
    int id=0,sum=0,sss=0; dw[u]=1;
    for(auto v:G[u]){
        if(v!=fa){
            dfs(v,u);
            ++sss;
            sz[u]+=sz[v];
            dw[u]=max(dw[u],dw[v]+1);
        }
    }
    id=sss+1; sum=0;
    for(int i=1;i<=n;++i) sf[id][i]=0;
    sf[id][0]=1; db[id]=0;
    for(auto v:G[u]){
        if(v==fa) continue;
        --id;
        for(int j=0;j<=sum+dw[v];++j) sf[id][j]=0;
        for(int j=0;j<=sum;++j){
            for(int k=1;k<=dw[v];++k){
                add(sf[id][j+k],1ll*sf[id+1][j]*f[v][k]%mod);
            }
        }
        sum+=dw[v];
        db[id]=sum;
    }

    reverse(G[u].begin(),G[u].end());

    id=0; sum=0;
    for(int i=1;i<=n;++i) pf[id][i]=0;
    pf[id][0]=1; da[id]=0;
    for(auto v:G[u]){
        if(v==fa) continue;
        ++id;
        for(int j=0;j<=sum+dw[v];++j) pf[id][j]=0;
        for(int j=0;j<=sum;++j){
            for(int k=1;k<=dw[v];++k){
                add(pf[id][j+k],1ll*pf[id-1][j]*f[v][k]%mod);
            }
        }
        sum+=dw[v];
        da[id]=sum;
    }
    
    id=0;
    for(auto v:G[u]){
        if(v==fa) continue;
        ++id;
        for(int j=0;j<=sum;++j) tmp[j]=0;
        for(int j=0;j<=da[id-1];++j){
            for(int k=0;k<=db[id+1];++k){
                add(tmp[j+k],1ll*pf[id-1][j]*sf[id+1][k]%mod);
            }
        }
        for(int i=1;i<=dw[v];++i){
            for(int s=0;s<=sum-dw[v];++s){
                int z=1ll*f[v][i]*tmp[s]%mod*i%mod*inv[s+i]%mod;
                add(f[u][i+1],z);
                add(ans,1ll*z*(sz[u]-sz[v]-1)%mod);
            }
        }
    }
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<=N;++i) inv[i]=mod-1ll*(mod/i)*inv[mod%i]%mod;
    cc=read(); Te=read();
    while(Te--){
        n=read();
        bool fl=1;
        for(int i=1;i<n;++i){
            int uu=read(); int vv=read();
            G[uu].push_back(vv);
            G[vv].push_back(uu);
            if(uu!=i || vv!=i+1) fl=0;
        }
        if(fl){
            write(0);
            putchar('\n');
            continue;
        }
        ans=0;
        dfs(1,0);
        write(ans);
        putchar('\n');
        cle();
    }
    return 0;
}