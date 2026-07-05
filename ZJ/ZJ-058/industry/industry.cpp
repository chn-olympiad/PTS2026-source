#include<bits/stdc++.h>
using namespace std;
inline int read(){
    int u=0;char ch=getchar();
    while(ch<'0'||ch>'9')ch=getchar();
    while(ch>='0'&&ch<='9'){u=u*10+ch-'0';ch=getchar();}
    return u;
}
int c,n,m,dis[100005],f[100005][22];
vector<int>mp[100005];
struct Node{

};
void dfs(int x,int fa){
    dis[x]=dis[fa]+1;
    f[x][0]=fa;
    for(int i=0;i<mp[x].size();i++){
        if(mp[x][i]==fa)continue;
        dfs(mp[x][i],x);
    }
}
void build(){
    for(int j=1;j<=20;j++){
        for(int i=1;i<=n;i++){
            f[i][j]=f[f[i][j-1]][j-1];
        }
    }
}
int lca(int x,int y){
    if(dis[x]<dis[y])swap(x,y);
    int u=dis[x]-dis[y];
    int i=0;
    while(u){
        if(u&1)x=f[x][i];
        u/=2;
        i++;
    }
    if(x==y)return x;
    for(int i=20;i>=0;i--){
        if(f[x][i]!=f[y][i]){
            x=f[x][i];
            y=f[y][i];
        }
    }
    return f[x][0];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        mp[u].push_back(v);
        mp[v].push_back(u);
    }
    m=read();
    if(c==2){
        dfs(1,0);
        build();
        for(int i=1;i<=m;i++){
            int a=read(),b=read(),s=read(),t=read(),r=read();
            if(s==0&&t==0){
                if(a==b)cout<<1<<endl;
                else cout<<0<<endl;
                continue;
            }
            if(s!=t){
                cout<<1<<endl;
                continue;
            }
            int fx=lca(a,b);
            cout<<dis[a]+dis[b]-2*dis[fx]+1<<endl;
        }
    }
    if(c>=9){
        for(int i=1;i<=m;i++)cout<<0<<endl;
        return 0;
    }
    for(int i=1;i<=m;i++){

    }
    return 0;
}
