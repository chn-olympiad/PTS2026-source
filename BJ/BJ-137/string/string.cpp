#include <bits/stdc++.h>
#define CO const
#define PB push_back
using namespace std;
using CI=CO int;
using LL=long long;using CL=CO LL;
constexpr int N=155,M=2005;
#define FOR(i,l,r) for(int i=(l);i<=(r);++i)
#define FER(i,r,l) for(int i=(r);i>=(l);--i)
int n,m;
char c[N];
int ch[N*N/2][2],fr[N*N/2],to[N*N/2],de[N*N/2],h;
void add(CI l,CI r){
    int u=0;
    FOR(i,l,r){
        if(ch[u][c[i]-'0']==0){
            ch[u][c[i]-'0']=++h;
            to[h]=to[u];
        }
        u=ch[u][c[i]-'0'];
        if(u<=n)to[u]=u;
        fr[u]=l,de[u]=i;
    }
}
int find(int u,CI l,CI r){
    if(u==0)return 0;
    FOR(i,l,r){
        if(ch[u][c[i]-'0']==0)return u;
        u=ch[u][c[i]-'0'];
    }
    return u;
}
int ne[N*N/2][2];
int f[N*N/2][M][2];
array<int,4>la[N*N/2][M][2];
queue<array<int,3>>q;
void did(CI i,CI j,CI k,CI a,array<int,4> laa){
    if(j>m||f[i][j][k]<=a)return;
    f[i][j][k]=a;
    q.push({i,j,k});
    la[i][j][k]=laa;
}
void out(CI i,CI j,CI k){
    if(i==0&&j==0&&k==0)return;
    auto&laa=la[i][j][k];
    cout<<laa[3];
    out(laa[0],laa[1],laa[2]);
}
void sol(){
    cin>>n>>m;
    FOR(i,1,n)cin>>c[i];
    FOR(i,0,h)ch[i][0]=ch[i][1]=0;
    h=0,de[0]=-1;
    FOR(i,1,n)add(i,n);
    FOR(i,0,h)FOR(k,0,1){
        FOR(j,0,m)f[i][j][k]=1e9;
        ne[i][k]=find(ch[0][k],fr[i],de[i]);
    }
    while(!q.empty())q.pop();
    did(0,0,0,0,{0,0,0,0});
    while(!q.empty()){
        CI i=q.front()[0],j=q.front()[1],k=q.front()[2];q.pop();
        if(j==m&&k){
            out(i,j,k);
            cout<<'\n';
            return;
        }
        FOR(nx,0,1){
            int nex=ne[i][nx];
            int no=to[nex],ad=no;
            if(to[ch[no][0]]==no||ch[no][0]==0)ad=f[i][j][k]+1;
            if(no==n)ad=n-1;
            did(nex,j+ad,k||nex==n,f[i][j][k]+1,{i,j,k,nx});
        }
    }
    cout<<"Impossible"<<'\n';
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C,T;
    cin>>C>>T;
    while(T--)sol();
    return 0;
}