#include<bits/stdc++.h>
using namespace std;
struct FSI{
    template<typename T>
    FSI& operator >> (T&res){
        res=0;T f=1;char ch=getchar();
        while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
        while(isdigit(ch)){res=(res*10)+(ch-48);ch=getchar();}
        res*=f;
        return *this;
    }
} scan;
const int mod=998244353;
struct modint{
    int val;
    modint(){val=0;}
    modint(int _v){val=_v<0?(_v%mod+mod)%mod:_v;}
    friend modint operator + (const modint &a,const modint &b){
        modint res(a.val+b.val);
        res.val=res.val>=mod?res.val-mod:res.val;
        return res;
    }
    friend modint operator * (const modint &a,const modint &b){
        return modint(1ll*a.val*b.val%mod);
    }
    friend modint operator - (const modint &a,const modint &b){
        modint res(a.val+mod-b.val);
        res.val=res.val>=mod?res.val-mod:res.val;
        return res;
    }
    friend modint operator - (const modint &a){
        modint res(mod-a.val);
        res.val=res.val>=mod?res.val-mod:res.val;
        return res;
    }
    void operator += (const modint &a){
        val+=a.val;
        val=val>=mod?val-mod:val;
    }
    void operator *= (const modint &a){
        val=1ll*val*a.val%mod;
    }
    
};
modint qpow(modint a,int b){
    modint res(1);
    while(b){
        if(b&1) res*=a;
        a*=a,b>>=1;
    }
    return res;
}
namespace baoli{
    const int N=5005;
    int son[N],n;
    vector<int> G[N];
    modint p[N];
    void init(int u,int fa){
        for(int i=0;i<G[u].size();i++){
            if(G[u][i]==fa){
                swap(G[u][i],G[u].back());
                break;
            }
        }
        if(G[u].back()==fa) G[u].pop_back();
        for(int v:G[u]){
            init(v,u);
        }
    }
    int line[N];
    modint tot;
    void calc(int u){
        if(G[u].empty()){
            line[u]=1;
            return;
        }
        for(int v:G[u]) calc(v);
        line[u]=line[son[u]]+1;
        int sum=0;
        for(int v:G[u]) sum+=line[v];
        tot=tot*line[son[u]]*qpow(sum,mod-2);
    }
    void dfs(int i){
        if(i==n+1){
            tot=modint(1);
            calc(1);
            for(int j=1;j<=n;j++) if(son[j]) p[son[j]]+=tot;
            return;
        }
        if(G[i].empty()) son[i]=0,dfs(i+1);
        else {
            for(int j=0;j<G[i].size();j++){
               son[i]=G[i][j];
                dfs(i+1);
            }
        }
    }
    modint E[N];
    void calcu(int u,int fa){
        if(u!=1) E[u]=p[u]*E[fa]+(1-p[u])*(E[fa]+1);
        else E[u]=0;
        for(int v:G[u]){
            if(v==fa) continue;
            calcu(v,u);
        }
    }
    void work(){
        scan>>n;
        for(int i=1,u,v;i<n;i++){
            scan>>u>>v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        init(1,0);
        dfs(1);
        calcu(1,0);
        modint res(0);
        for(int i=1;i<=n;i++) res+=E[i];
        printf("%d\n",res.val);
        for(int i=1;i<=n;i++) G[i].clear(),p[i]=E[i]=0;
    }
};
namespace rubbish{
    const int N=5005;
    vector<int> G[N];
    modint p[N];//P of u become heavy son
    map<int,modint> mp[N];
    int chosen[N];
    void xfs(vector<int> &s,int i,int sum,modint pp){
        if(i==s.size()){
            modint inv=qpow(modint(sum),mod-2);
            for(int j=0;j<i;j++){
                p[s[j]]+=chosen[j]*inv*pp;
            }
            return;
        }
        for(auto t:mp[s[i]]){
            chosen[i]=t.first;
            xfs(s,i+1,sum+t.first,pp*t.second);
        }
    }
    void dfs(int u,int fa){
        int cnt=0;
        vector<int> s;
        for(int v:G[u]){
            if(v==fa) continue;
            cnt++,s.emplace_back(v);
            dfs(v,u);
        }
        if(cnt==0){
            mp[u][1]=modint(1);
            return;
        }
        if(cnt==1){
            for(int v:G[u]){
                if(v!=fa){
                    p[v]=1;
                    for(auto t:mp[v]) mp[u][t.first+1]=t.second;
                }
            }
            return;
        }
        for(int x:s){
            printf("mp[%d] = \n",x);
            for(auto t:mp[x]) printf("%d p of len = %d\n",t.second.val,t.first);
        }
        xfs(s,0,0,1);
        for(int v:G[u]){
            if(v==fa) continue;
            for(auto t:mp[v]) mp[u][t.first+1]+=t.second*p[v];
        }
    }
    modint E[N];
    void calc(int u,int fa){
        if(u!=1) E[u]=p[u]*E[fa]+(1-p[u])*(E[fa]+1);
        else E[u]=0;
        for(int v:G[u]){
            if(v==fa) continue;
            calc(v,u);
        }
    }
    void work(){
        int n;
        scan>>n;
        for(int i=1,u,v;i<n;i++){
            scan>>u>>v;
            G[u].emplace_back(v);
            G[v].emplace_back(u);
        }
        dfs(1,0),calc(1,0);
        for(int i=1;i<=n;i++) printf("%d%c",p[i].val," \n"[i==n]);
        for(int i=1;i<=n;i++) printf("%d%c",E[i].val," \n"[i==n]);
        modint res(0);
        for(int i=1;i<=n;i++) res+=E[i];
        printf("%d\n",res.val);
        for(int i=1;i<=n;i++) G[i].clear(),mp[i].clear(),p[i]=E[i]=0;
    }
}
namespace lineA{
    void work(){
        int n;
        scan>>n;
        for(int i=1,u,v;i<n;i++){
            scan>>u>>v;
        }
        printf("0\n");
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    scan>>c>>T;
    if(c==6||c==7){
        while(T--) lineA::work();
        return 0;
    }
    while(T--) baoli::work();
    return 0;
}