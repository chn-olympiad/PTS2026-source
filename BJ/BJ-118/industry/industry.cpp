#include <bits/stdc++.h>
using namespace std;
int readd(){
    char c=getchar();int f=0,fu=1;
    while(c!='-'&&(c<'0'||c>'9'))c=getchar();
    if(c=='-')fu=-1,c=getchar();
    while(c>='0'&&c<='9')f=f*10+c-'0',c=getchar();
    return f*fu;
}
void output(int x){
    if(x<0)putchar('-'),x=-x;
    if(x>9)output(x/10);
    putchar(x%10+'0');
}
int c,n,m,f[2005][2005],s,t,ox,oy,r,dep[100005],dp[100005][21];
vector<int> g[100005];
struct nodes{
    vector<int> rec;
    int id;
} a[2005];
bool cmp(nodes x,nodes y){
    return x.rec>y.rec;
}
bool cmp2(int x,int y){
    return x>y;
}
void deal(int nw,int fa,int rt){
    if(g[nw].size()==1&&nw!=rt){
        a[nw].rec.push_back(0);
        return ;
    }
    for(auto ff:g[nw]){
        if(ff==fa)continue;
        deal(ff,nw,rt);
        for(auto j:a[ff].rec)a[nw].rec.push_back(j+1);
    }
    sort(a[nw].rec.begin(),a[nw].rec.end(),cmp2);
}
void dfs(int nw,int fa){
    dp[nw][0]=fa,dep[nw]=dep[fa]+1;
    for(auto f:g[nw]){
        if(f==fa)continue;
        dfs(f,nw);
    }
}void dealdp(){
    for(int j = 1;(1<<j)<=n;++j){
        for(int i = 1;i<=n;++i){
            dp[i][j]=dp[dp[i][j-1]][j-1];
        }
    }
}int lca(int x,int y){
    if(x==y)return x;
    if(dep[x]<dep[y])swap(x,y);
    for(int j = 20;j>=0;--j)if(dep[dp[x][j]]>=dep[y])x=dp[x][j];
    if(x==y)return x;
    for(int j = 20;j>=0;--j)if(dp[x][j]!=dp[y][j])x=dp[x][j],y=dp[y][j];
    return dp[x][0];
}int dis(int x,int y){
    int l=lca(x,y);
    return dep[x]+dep[y]-2*dep[l];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=readd(),n=readd();
    int u,v;
    for(int i = 1;i<n;++i){
        u=readd(),v=readd();
        g[u].push_back(v),g[v].push_back(u);
    }
    if(c>=5&&c<=8){
        for(int i = 1;i<=n;++i){
            for(int j = 0;j<=n;++j)a[j].id=j,a[j].rec.clear();
            deal(i,0,i);
            sort(a+1,a+n+1,cmp);
            int k=0,bas=1;
            for(int j = 1;j<=n;++j){
                if(a[j].rec != a[j-1].rec)k+=bas,bas=0;
                f[i][a[j].id]=k,++bas;
            }
        }
        m=readd();
        while(m--){
            s=readd(),t=readd(),ox=readd(),oy=readd(),r=readd();
            if(f[s][t]<=r){
                output(1);putchar('\n');
            }else{
                output(0);putchar('\n');
            }
        }
    }else if(c==2){
        dfs(1,0);
        dealdp();
        m=readd();
        while(m--){
            s=readd(),t=readd(),ox=readd(),oy=readd(),r=readd();
            if(!ox&&!oy){
                if(s==t){
                    output(1);putchar('\n');
                }else{
                    output(0);putchar('\n');
                }
            }else if(!ox||!oy){
                output(1);putchar('\n');
            }else{
                output(dis(s,t)+1);putchar('\n');
            }
        }
    }
    
    return 0;
}
/*
g++ industry.cpp -O2 -static -std=gnu++14 -o industry
*/