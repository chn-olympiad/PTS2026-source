#include<bits/stdc++.h>
using namespace std;
const int MAXN=2e5+10;
const int N=2e3+10;
int n,c,m,dep[MAXN],jp[MAXN][20];
vector<int>vec[MAXN];
void dfs(int now,int f){
    jp[now][0]=f;dep[now]=dep[f]+1;
    for(int i=1;i<=18;i++) jp[now][i]=jp[jp[now][i-1]][i-1];
    for(int to:vec[now]){
        if(to==f) continue;
        dfs(to,now);
    }
}
int LCA(int x,int y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=18;i>=0;i--) if(dep[jp[x][i]]>=dep[y]) x=jp[x][i];
    if(x==y) return x;
    for(int i=18;i>=0;i--){
        if(jp[x][i]^jp[y][i]) x=jp[x][i],y=jp[y][i];
    }return jp[x][0];
}
int dist(int x,int y){
    return dep[x]+dep[y]-2*dep[LCA(x,y)]+1;
}
int b[N][N],len[MAXN],g[N][N];
void dfs2(int now,int f){
    int son=0;len[now]=1;
    for(int to:vec[now]){
        if(to==f) continue;
        dfs2(to,now);++son;
        len[now]=max(len[now],len[to]+1);   
    }for(int j=1;j<=len[now];j++) b[now][j]=0;
    for(int to:vec[now]){
        if(to==f) continue;
        for(int j=1;j<=len[to];j++) b[now][j+1]+=b[to][j],b[now][j]+=b[to][j]; 
    }
    if(!son) b[now][1]=1;
}
int in[MAXN];
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL),cout.tie(NULL);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        vec[u].push_back(v);
        vec[v].push_back(u);
        in[u]++;in[v]++;
    }dfs(1,0);int rt=0;
    for(int i=1;i<=n;i++) if(in[i]==n-1) rt=i;
    int m;cin>>m;
    while(m--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(r==1){
            if(ox&&oy) cout<<dist(s,t)<<'\n';
            else if((!ox)&&(!oy)) cout<<(s==t)<<'\n';
            else cout<<1<<'\n';  
        }
        else if(rt){
            int ans=0;
            int a[4],b[4];int tot0=0,tot1=0;
            if((!ox)||(s==t)) a[++tot0]=s;
            else{
                a[++tot0]=s;a[++tot0]=rt;
                if(s!=rt&&t!=rt) a[++tot0]=t;
            }
            if((!oy)||(s==t)) b[++tot1]=t;
            else{
                b[++tot1]=s;b[++tot1]=rt;
                if(s!=rt&&t!=rt) b[++tot1]=t;
            }
            for(int i=1;i<=tot0;i++){
                for(int j=1;j<=tot1;j++){
                    int x=a[i],y=b[j];
                    if(x==y) ++ans;
                    else if(x==rt||y==rt) ans+=(r>=2);
                    else ans+=(r>=3);
                }
            }cout<<ans<<'\n';
        }else{
            dfs2(s,0);int sum=1;
            for(int i=1;i<=n;i++){
                int fl=1;
                for(int j=max(len[i],len[t]);j>=1;j--){
                    if(j>len[i]) b[i][j]=0;
                    if(j>len[t]) b[t][j]=0;
                    if(b[i][j]>b[t][j]){
                        fl=0;break;
                    }
                    else if(b[i][j]<b[t][j]){
                        fl=2;break;
                    }
                }
                if(fl==2) continue;
                if(!fl){
                    sum++;continue;
                }
            }
            cout<<(sum<=r)<<'\n';
        }
    }
    return 0;
}