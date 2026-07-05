#include<bits/stdc++.h>
#define reg register
#define mp make_pair
#define int long long
#define pi pair<int,int>
#define il inline
#define db double
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
const int lg=17,N=1e5+5,M=2005;
int n,rot,d[N],f[N][20];
int typ[M][M];
bool flag[M][M],vis[M];
vector<int>s[N],tonx,tony,son[M];
void dfs(int u,int fa){
    d[u]=d[f[u][0]=fa]+1;
    for(reg int i=1;i<=lg;i++)
        f[u][i]=f[f[u][i-1]][i-1];
    for(auto v:s[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
int dis(int x,int y){
    int res=0;
    if(d[x]<d[y])swap(x,y);
    for(reg int i=lg;i>=0;i--){
        if(d[f[x][i]]>=d[y]){
            res+=(1<<i);
            x=f[x][i];
        }
    }
    if(x==y)return res+1;
    for(reg int i=lg;i>=0;i--){
        if(f[x][i]!=f[y][i]){
            res+=(1<<i)*2;
            x=f[x][i];
            y=f[y][i];
        }
    }
    return res+3;
}
void init(int u,int fa){
    son[u].clear();
    for(auto v:s[u]){
        if(v==fa)continue;
        init(v,u);
        son[u].push_back(v);
        for(auto c:son[v])
            son[u].push_back(c);
    }
}
bool cmp(int a,int b){
    if(!a||!b)return 0;
    if(a==b)return 1;
    if(flag[a][b])return (typ[a][b]>0);
    if(flag[b][a]){
        flag[a][b]=1;
        if(typ[b][a]==2)typ[a][b]=2;
        else typ[a][b]=typ[b][a]^1;
        return (typ[a][b]>0);
    }
    if(son[a].size()&&!vis[a]){
        vis[a]=1;
        sort(son[a].begin(),son[a].end(),cmp);
    }
    if(son[b].size()&&!vis[b]){
        vis[b]=1;
        sort(son[b].begin(),son[b].end(),cmp);
    }
    bool ok=0,res=0;
    for(reg int i=0;i<min(son[a].size(),son[b].size());i++){
        cmp(son[a][i],son[b][i]);
        if(typ[son[a][i]][son[b][i]]==2)continue;
        ok=1,typ[a][b]=typ[son[a][i]][son[b][i]];
    }
    flag[a][b]=1;
    if(!ok){
        if(son[a].size()==son[b].size()){
            typ[a][b]=2;
            return 1;
        }
        return typ[a][b]=(son[a].size()>son[b].size());
    }else{
        return (typ[a][b]>0);
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int opt=read();
    n=read();
    for(reg int i=1;i<n;i++){
        int u=read(),v=read();
        s[u].push_back(v);
        s[v].push_back(u);
    }
    if(opt==1){
        for(reg int i=1;i<=n;i++){
            if(s[i].size()==n-1){
                rot=i;
            }
        }
    }
    dfs(1,0);
    int Q=read();
    while(Q--){
        int x=read(),y=read();
        int typx=read(),typy=read();
        int r=read();
        if(x==y){
            printf("%d\n",(r>=1));
            continue;
        }
        if(opt==1){
            tonx.clear();
            tony.clear();
            if(!typx){
                tonx.push_back(x);
            }else{
                tonx.push_back(x);
                tonx.push_back(y);
                if(x!=rot&&y!=rot)
                    tonx.push_back(rot);
            }
            if(!typy){
                tony.push_back(y);
            }else{
                tony.push_back(x);
                tony.push_back(y);
                if(x!=rot&&y!=rot)
                    tony.push_back(rot);
            }
            int ans=0;
            for(auto i:tonx){
                for(auto j:tony){
                    if(i==rot){
                        if(j==rot)ans+=(r>=1);
                        else ans+=(r>=2);
                    }else{
                        if(j==i)ans+=(r>=1);
                        else if(j==rot)ans+=(r>=2);
                        else ans+=(r>=3);
                    }
                }
            }
            printf("%lld\n",ans);
            continue;
        }
        if(opt==2){
            int ans=0;
            if(!typx){
                if(typy)ans=1;
            }else{
                if(!typy)ans=1;
                else{
                    ans=dis(x,y);
                }
            }
            printf("%lld\n",ans);
            continue;
        }
        if(opt<=4){
            if(dis(x,y)>2){
                printf("0\n");
                continue;
            }
            printf("1\n");
            continue;
        }
        if(opt<=8){
            init(x,0);
            for(reg int i=1;i<=n;i++)
                for(reg int j=1;j<=n;j++)
                    flag[i][j]=typ[i][j]=0;
            for(reg int i=1;i<=n;i++)
                vis[i]=0;
            for(reg int i=1;i<=n;i++){
                for(reg int j=1;j<=n;j++){
                    cmp(i,j);
                }
            }
            int sum=1;
            for(reg int i=1;i<=n;i++){
                if(i==y)continue;
                sum+=(typ[i][y]==1);
            }
            printf("%d\n",(sum<=r));
            continue;
        }
    }
    return 0;
}
