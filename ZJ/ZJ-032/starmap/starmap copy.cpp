#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn=505;
void init(int c, int t) {
    return;
}
int du[maxn],id[maxn],f[maxn],pre[maxn];
bool e[maxn][maxn];
int N;
void DFS(int t,int d,int anc){
    f[t]=anc;
    for(int ad=0;ad<=d;++ad){
        int dl=d-ad;
        if(ad>N-1-t||dl>t) continue;
        if(f[t+ad-dl]==-1){
            pre[t+ad-dl]=t;
            DFS(t+ad-dl,d,anc);
        }
    }
}
namespace Sub1{
    int n,m,k;
    int bas[105];
    int id[maxn][maxn],tot,a[maxn];
    void Add(int v){
        for(int i=27;~i;--i){
            if(v&(1<<i)){
                if(!bas[i]){
                    bas[i]=v;
                    break;
                }else{
                    v^=bas[i];
                }
            }
        }
    }
    void DFS(int i,int cnt){
        if(cnt+(n-i+1)<k) return ;
        if(i>n){
            int val=0;
            for(int t=1;t<=k;++t){
                for(int s=t+1;s<=k;++s){
                    val|=(1<<(id[a[s]][a[t]]-1));
                }
            }
            Add(val);
            return ;
        }
        DFS(i+1,cnt);
        if(cnt<k) a[++cnt]=i;
        DFS(i+1,cnt);
    }
    int ans=0;
    void calc(int i,int s,int num){
        if(num+i+1<=ans) return ;
        if(i==-1){
            ans=max(ans,num);
            return ;
        }
        if(s&(1<<i)){
            calc(i-1,s,num+1);
            if(bas[i]) calc(i-1,s^bas[i],num);
        }else{
            if(bas[i]) calc(i-1,s^bas[i],num+1);
            calc(i-1,s,num);
        }
    }
    void main(int n,int m,int k,vector<int> u,vector<int> v){
        tot=0;
        for(int i=1;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                id[j][i]=id[i][j]=++tot;
            }
        }
        for(int i=0;i<=tot;++i) bas[i]=0;
        int S=0;
        for(int i=1;i<=m;++i){
            S|=(1<<(id[u[i-1]][v[i-1]]-1));
        }
        DFS(1,0);
        ans=0;
        calc(27,S,0);
        report(ans);
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    N=n;
    if(k==3){
        for(int i=1;i<=n;++i) du[i]=0;
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j){
                e[i][j]=0;
            }
        }
        for(int i=1;i<=m;++i){
            du[u[i-1]]++;
            du[v[i-1]]++;
            e[u[i-1]][v[i-1]]=e[v[i-1]][u[i-1]]=1;
        }
        int num=0;
        for(int i=1;i<=n;++i){
            if((n-1-du[i])&1){
                ++num;
            }
        }
        report(n*(n-1)/2-num/2);
        for(int i=1;i<=n;++i){
            e[i][i]=1;int top=0;
            for(int j=1;j<=n;++j){
                if(!e[i][j]){
                    id[++top]=j;
                }
            }
            for(int t=1;t+1<=top;t+=2){
                invert(vector<int>{i,id[t],id[t+1]});
                e[i][id[t]]=e[id[t]][i]=1;
                e[i][id[t+1]]=e[id[t+1]][i]=1;
                e[id[t]][id[t+1]]^=1;
                e[id[t+1]][id[t]]^=1;
            }
        }
        return ;
    }
    if(n<=8){
        Sub1::n=n;
        Sub1::m=m;
        Sub1::k=k;
        Sub1::main(n,m,k,u,v);
        return ;
    }
    memset(f,-1,sizeof f);
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            e[i][j]=0;
        }
    }
    for(int t=n-1;t>=0;--t){
        if(f[t]==-1){
            assert(t!=0);
            pre[t]=t;
            DFS(t,k-1,t);
        }
    }
    cerr<<k<<" "<<n<<" "<<m<<endl;
    // for(int t=0;t<=n-1;++t) cerr<<f[t]<<' ';cerr<<endl;
    for(int i=1;i<=n;++i) du[i]=0;
    for(int i=1;i<=m;++i){
        du[u[i-1]]++;
        du[v[i-1]]++;
        e[u[i-1]][v[i-1]]=e[v[i-1]][u[i-1]]=1;
    }
    int num=0;
    for(int i=1;i<=n;++i){
        num+=(n-1-f[du[i]]);
    }
    if(num==0&&(k*(k-1)/2)%2==0&&(n*(n-1)/2-m)%2!=0) num+=2;
    // cerr<<n*(n-1)<<" "<<num<<endl;
    report(n*(n-1)/2-num/2);
    // report(6);  
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}