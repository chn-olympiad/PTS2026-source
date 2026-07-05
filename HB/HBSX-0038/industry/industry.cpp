#include<bits/stdc++.h>
using namespace std;
#define enl putchar('\n')
#define spc putchar(' ')
#define int long long
#define vint vector<int>
int read(){
    int res=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        res=(res<<3)+(res<<1)+(c^48);
        c=getchar();
    }
    return res*f;
}
const int N=105;
int c,n,m;
vint g[100005];
int lmc[N][N];
int ff[N][N];
// bool cmp(int A,int B){

// }
int mua=1;
int f1(int x,int y){
    if(x==mua){
        if(y==mua)return 1;
        else return 2;
    }
    else{
        if(y==mua)return 2;
        if(y==x)return 1;
        return 3;
    }
}
vint getS(int s,int t,int op){
    vector<int>vec;
    vec.push_back(s);
    if(op==1){
        if(s!=t)vec.push_back(t);
        if(s!=mua&&t!=mua&&s!=t)vec.push_back(mua);
    }
    return vec;
}
int dep[100005],f[100005][19];
void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    f[u][0]=fa;
    for(int i=1;i<=18;i++)f[u][i]=f[f[u][i-1]][i-1];
    for(auto v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=18;i>=0;i--){
        if(dep[f[x][i]]>=dep[y])x=f[x][i];
    }
    if(x==y)return x;
    for(int i=18;i>=0;i--){
        if(f[x][i]!=f[y][i])
            x=f[x][i],y=f[y][i];
    }
    return f[x][0];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read();n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    if(c==1){
        for(int i=1;i<=n;i++)if(g[i].size()!=1)mua=i;
        m=read();
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            int ans=0;
            s=read();t=read();ox=read();oy=read();r=read();
            vint X=getS(s,t,ox),Y=getS(t,s,oy);
            for(auto x:X)
                for(auto y:Y)
                    if(f1(x,y)<=r)
                        ans++;
            printf("%lld\n",ans);
        }
        return 0;
    }
    if(c==2){
        m=read();
        for(int i=1;i<=m;i++){
            int s,t,ox,oy,r;
            int ans=0;
            s=read();t=read();ox=read();oy=read();r=read();
            if(s==t)ans=1;
            else{
                if(ox==0&&oy==0)ans=0;
                else if(ox==1&&oy==1){
                    int l=lca(s,t);
                    ans=dep[s]-dep[l]+dep[t]-dep[l]+1;
                }
                else ans=1;
            }
            printf("%lld\n",ans);
        }
        return 0;
    }
    puts("See You Again!");
    return 0;
}