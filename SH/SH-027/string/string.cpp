#include<bits/stdc++.h>
using namespace std;
int fa[209],ch[209][2],f[209],g[209],h[209];
char s[209];
int n,m;
queue<int> q;
struct node{
    int x,y,z;bool w;
    int fa;
};
bitset<3001> vis[2][201][3001];
vector<node> Q;
void dfs(int id){
    if(!id)return;
    dfs(Q[id].fa);
    node tmp=Q[Q[id].fa];
    int x=tmp.x,y=tmp.y,z=tmp.z,w=tmp.w;
    node t=Q[id];
    int xx=ch[x][0],yy=y+g[x],zz=z+(f[xx]-(xx==n))+yy;
    bool ww=w||(xx==n);
    if(xx==t.x&&yy==t.y&&zz==t.z&&ww==t.w){
        cout<<"0";
    }
    else cout<<"1";
}
void solve(){
    cin>>n>>m>>(s+1);s[n+1]=0;
    for(int i=0;i<=n;i++)fa[i]=ch[i][0]=ch[i][1]=f[i]=g[i]=0;
    for(int i=1;i<=n;i++)ch[i-1][s[i]-'0']=i;
    for(int i=0;i<2;i++)if(ch[0][i])q.push(ch[0][i]);
    while(!q.empty()){
        int u=q.front();q.pop();
        for(int i=0;i<2;i++){
            if(ch[u][i]){
                fa[ch[u][i]]=ch[fa[u]][i];
                q.push(ch[u][i]);
            }
            else{
                ch[u][i]=ch[fa[u]][i];
            }
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;i+j-1<=n;j++){
            if(s[j]==s[i+j-1])h[i]=j;
            else break;
        }
    }
    for(int i=0;i<=n;i++){
        for(int j=1;j<=i;j++){
            int len=i-j+1;
            bool flag=1;
            for(int t=1;t<=len&&flag;t++){
                if(s[t]!=s[j+t-1])flag=0;
            }
            if(s[len+1]>'0'&&flag)++g[i];
            if(flag)++f[i];
        }g[i]+=(s[1]=='1');
    }
    for(int i=0;i<=n;i++){
        for(int j=0;j<=m;j++)vis[0][i][j].reset(),vis[1][i][j].reset();
    }
    vis[0][0][0][0]=1;
    Q.clear();
    Q.push_back(node{0,0,0,0,0});
    int head=0;
    while(head<Q.size()){
        node tmp=Q[head];++head;
        int x=tmp.x,y=tmp.y,z=tmp.z;bool w=tmp.w;
        {
            int xx=ch[x][0],yy=y+g[x],zz=z+(f[xx]-(xx==n))+yy;
            bool ww=w||(xx==n);
            if(zz==m&&ww==1){
                dfs(head-1);cout<<"0\n";return;
            }
            if(yy+zz<=m){
                if(!vis[ww][xx][yy][zz]){
                    node t=node{xx,yy,zz,ww,head-1};
                    vis[ww][xx][yy][zz]=1;
                    Q.push_back(t);
                }
            }
        }
        {
            int xx=ch[x][1],yy=y,zz=z+(f[xx]-(xx==n))+yy;
            bool ww=w||(xx==n);
            if(zz==m&&ww==1){
                dfs(head-1);cout<<"1\n";return;
            }
            if(yy+zz<=m){
                if(!vis[ww][xx][yy][zz]){
                    node t=node{xx,yy,zz,ww,head-1};
                    vis[ww][xx][yy][zz]=1;
                    Q.push_back(t);
                }
            }
        }
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int C,T;cin>>C>>T;while(T--)solve();return 0;
}