#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int NN=998244353;
int n;
int dep[100100],mx[100100];
int sz[100100];
int f[5050][5050];
int fp[100100],ff[100100];
int ni[100100];
int ans;
vector<int>g[100100];
void add(int &x,int y){
    x=(x+y)%NN;
}

int mi(int x,int y){
    int sum=1;
    for (;y;y>>=1,x=x*x%NN)
    if(y&1)sum=sum*x%NN;
    return sum;
}
void dfs(int x,int pa){
    // cerr<<x<<"##"<<pa<<"\n";
    dep[x]=dep[pa]+1;
    mx[x]=dep[x];sz[x]=1;
    int sn=0;
    for (auto y:g[x])
    if(y!=pa){
        dfs(y,x),mx[x]=max(mx[x],mx[y]),sz[x]+=sz[y];
        if(mx[x]==mx[y])sn=y;
    }
    for (int i=0;i<=n;i++)
    ff[i]=fp[i]=0,f[x][i]=0;
    ff[0]=1;
    int pre=0;
    for (auto y:g[x])
    if(y!=pa&&y!=sn){
        // cerr<<x<<"$$$"<<pre<<" "<<y<<'\n';
        for (int i=0;i<=pre;i++)
        for (int j=1;j<=mx[y]-dep[x];j++)
        add(fp[i+j],ff[i]*f[y][j]);
        pre+=mx[y]-dep[x];
        for (int i=0;i<=pre;i++)
        ff[i]=fp[i],fp[i]=0;
    }
    if(sn!=0){
        int y=sn,sum=0;
        // cerr<<x<<"!!"<<y<<" "<<pre<<"\n";
        for (int i=0;i<=pre;i++)
        for (int j=1;j<=mx[y]-dep[x];j++)
        add(fp[i+j],ff[i]*f[y][j]),add(sum,ff[i]*f[y][j]%NN*ni[i+j]%NN*j),
        add(f[x][j+1],ff[i]*f[y][j]%NN*ni[i+j]%NN*j);//,cerr<<ff[i]<<" "<<i<<" "<<f[x][j+1]*6%NN<<"###\n";
        add(ans,sum*(sz[x]-1-sz[y]));
        pre+=mx[y]-dep[x];
        for (int i=0;i<=pre;i++)
        ff[i]=fp[i],fp[i]=0;
    }else f[x][1]=1;

    // cerr<<x<<"%%%\n";
    // for (int i=1;i<=n;i++)
    // cerr<<i<<" "<<f[x][i]*6%NN<<"\n";
    for (auto y:g[x])
    if(y!=pa&&y!=sn){
        for (int i=0;i<=n;i++)fp[i]=0;
        int now=0;
        while(f[y][now]==0)now++;
        for (int i=0;i<pre;i++)fp[i]=ff[i+now];
        // for (int i=0;i<pre;i++)
        // cout<<fp[i]<<" ";cout<<"****"<<y<<" "<<mx[y]-dep[x]<<"\n";
        int pp=mi(f[y][now],NN-2);
        for (int i=0;i<pre;i++){
            for (int j=now+1;j-now<=i&&j<=mx[y]-dep[x];j++){
                add(fp[i],-fp[i-(j-now)]*f[y][j]);
            }
            fp[i]=fp[i]*pp%NN;
        }

        // for (int i=0;i<pre;i++)
        // cout<<fp[i]<<" ";cout<<"****"<<x<<" "<<y<<" "<<mx[y]-dep[x]<<"\n";
        pre-=mx[y]-dep[x];
        int sum=0;
        for (int i=0;i<=pre;i++)
        for (int j=1;j<=mx[y]-dep[x];j++)
        add(sum,fp[i]*f[y][j]%NN*ni[i+j]%NN*j),add(f[x][j+1],fp[i]*f[y][j]%NN*ni[i+j]%NN*j);
        add(ans,sum*(sz[x]-1-sz[y]));
        pre+=mx[y]-dep[x];
    }
    // cerr<<x<<"%%%\n";
    // for (int i=1;i<=n;i++)
    // cerr<<i<<" "<<f[x][i]*4*5%NN<<"\n";
}
void solve(){
    cin>>n;ans=0;
    for (int i=1;i<=n;i++)
    g[i].clear();
    for (int i=1,x,y;i<n;i++)
    cin>>x>>y,g[x].push_back(y),g[y].push_back(x);
    dfs(1,0);
    ans=(ans+NN)%NN;
    cout<<ans<<"\n";
    // exit(0);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int id,T;
    cin>>id>>T;
    int nn=1e5;
    ni[0]=1;
    for (int i=1;i<=nn;i++)
    ni[i]=mi(i,NN-2);
    while(T--)solve();
}