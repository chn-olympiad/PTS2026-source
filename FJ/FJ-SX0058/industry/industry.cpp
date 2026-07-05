#include<bits/stdc++.h>
using namespace std;
inline int read(){
    char c=getchar();
    int x=0;
    for(;(c<'0')||(c>'9');c=getchar());
    for(;('0'<=c)&&(c<='9');c=getchar()){
        x=(x*10)+(c-'0');
    }
    return x;
}
const int N=100010;
vector<int>e[N];
int d[N],rt=1;
inline int solve(int S,int T,int R){
    int sum=0;
    if(S==rt){
        if(T==rt){
            ++sum;
        }
        else{
            if(R>1)++sum;
        }
    }
    else{
        if(T==S){
            ++sum;
        }
        else if(T==rt){
            if(R>1)++sum;
        }
        else{
            if(R>2)++sum;
        }
    }
    return sum;
}
int dep[N],ll[N],rr[N],z[N*2],tot=0;
inline void dfs(int x,int syg){
    ll[x]=rr[x]=++tot;
    z[tot]=x;
    for(int u:e[x]){
        if(u!=syg){
            dep[u]=dep[x]+1;
            dfs(u,x);
            rr[x]=++tot;
            z[tot]=x;
        }
    }
}
int lg[N*2],st[21][N*2],er[1010];
inline int get_lca(int x,int y){
    int lp=min(ll[x],ll[y]),rp=max(rr[x],rr[y]),op=lg[rp-lp+1];
    if(dep[st[op][lp]]<dep[st[op][rp-er[op]+1]]){
        return st[op][lp];
    }
    else{
        return st[op][rp-er[op]+1];
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C=read(),n=read(),m,x,y,S,T,ox,oy,R;
    long long ans;
    if(C==1){
        for(int i=1;i<=n-1;++i){
            x=read(),y=read();
            e[x].push_back(y);
            e[y].push_back(x);
            ++d[x];++d[y];
        }
        for(int i=1;i<=n;++i){
            if(d[i]==n-1)rt=i;
        }
        m=read();
        while(m--){
            ans=0;
            S=read(),T=read(),ox=read(),oy=read(),R=read();
            if(ox==0){
                if(oy==0){
                   ans+=solve(S,T,R);
                }
                else{
                    if(S==T){
                        ans+=solve(S,T,R);
                    }
                    else if((S==rt)||(T==rt)){
                        ans+=solve(S,S,R);
                        ans+=solve(S,T,R);
                    }
                    else{
                        ans+=solve(S,S,R);
                        ans+=solve(S,rt,R);
                        ans+=solve(S,T,R);
                    }
                }
            }
            else{
                if(oy==0){
                    if(S==T){
                        ans+=solve(S,T,R);
                    }
                    else if((S==rt)||(T==rt)){
                        ans+=solve(S,T,R);
                        ans+=solve(T,T,R);
                    }
                    else{
                        ans+=solve(S,T,R);
                        ans+=solve(rt,T,R);
                        ans+=solve(T,T,R);
                    }
                }
                else{
                    if(S==T){
                        ans+=solve(S,T,R);
                    }
                    else if((S==rt)||(T==rt)){
                        ans+=solve(S,S,R);
                        ans+=solve(T,S,R);
                        ans+=solve(S,T,R);
                        ans+=solve(T,T,R);
                    }
                    else{
                        ans+=solve(S,S,R);
                        ans+=solve(rt,S,R);
                        ans+=solve(T,S,R);
                        ans+=solve(S,rt,R);
                        ans+=solve(rt,rt,R);
                        ans+=solve(T,rt,R);
                        ans+=solve(S,T,R);
                        ans+=solve(rt,T,R);
                        ans+=solve(T,T,R);
                    }
                }
            }
            printf("%lld\n",ans);
        }
        return 0;
    }
    for(int i=1;i<=n-1;++i){
        x=read(),y=read();
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dep[1]=1;
    dfs(1,0);
    for(int i=2;i<=tot;++i){
        lg[i]=(lg[i>>1]+1);
    }
    for(int i=1;i<=tot;++i){
        st[0][i]=z[i];
    }
    er[0]=1;
    for(int i=1;i<=lg[tot];++i){
        er[i]=er[i-1]*2;
        for(int j=1;j+er[i]-1<=tot;++j){
            if(dep[st[i-1][j]]<dep[st[i-1][j+er[i-1]]]){
                st[i][j]=st[i-1][j];
            }
            else{
                st[i][j]=st[i-1][j+er[i-1]];
            }
        }
    }
    int _lca;
    if(C==2){
        m=read();
        while(m--){
            ans=0;
            S=read(),T=read(),ox=read(),oy=read(),R=read();
            if((ox==0)&&(oy==0)){
                if(S==T){
                    ans=1;
                }
                else{
                    ans=0;
                }
            }
            else if((ox==1)&&(oy==1)){
                _lca=get_lca(S,T);
                ans=dep[S]+dep[T]-(dep[_lca]*2)+1;
            }
            else{
                ans=1;
            }
            printf("%lld\n",ans);
        }
    }
    else{
        long long js;
        m=read();
        while(m--){
            ans=1;
            S=read(),T=read(),ox=read(),oy=read(),R=read();
            js=dep[S]+dep[T]-(dep[_lca]*2)+1;
            if(ox==1)ans=(ans*js);
            if(oy==1)ans=(ans*js);
            printf("%lld\n",ans);
        }
    }
    return 0;
}
