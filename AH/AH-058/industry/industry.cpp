#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
int c,n,m;
const int N=100050,mod=998244353;
vector<int>g[N];
int h[N],de[N],mxde[N],rk[N],Fa[N];
int f[5050][5050];
void dfs(int x,int fa){
    Fa[x]=fa;
    mxde[x]=de[x]=de[fa]+1;
    h[x]=114514;
    long long s=1;
    for(int i=0;i<g[x].size();i++){
        if(g[x][i]==fa){continue;}
        int v=g[x][i];
        dfs(v,x);
        mxde[x]=max(mxde[x],mxde[v]+de[v]);
        h[x]+=h[v];
        s*=h[v];
        s%=mod;
        if(h[x]>=mod)h[x]-=mod;
    }
    h[x]=(h[x]+s)%mod;
    mxde[x]-=de[x];
}
bool cmp(int x,int y){
    if(mxde[x]!=mxde[y])return mxde[x]>mxde[y];
    if(h[x]==h[y])return 0;
    for(int i=0;i<g[x].size();i++){
        if(i>=g[y].size())return 1;
        int vx=g[x][i];
        int vy=g[y][i];
        if(h[vx]!=h[vy]){
            return rk[vx]<rk[vy];
        }
    }
    return 1;
}
void solve(int x){
    dfs(x,0);
    int md=mxde[x]+1;
    for(int I=md;I>=2;I--){
        vector<int>v;
        for(int i=1;i<=n;i++){
            if(de[i]==I)sort(g[i].begin(),g[i].end(),cmp);
            if(de[i]>=I)v.push_back(i);
        }
        sort(v.begin(),v.end(),cmp);
        for(int i=0;i<v.size();i++){
            int I=v[i];
            if(i==0||h[v[i]]!=h[v[i-1]])rk[I]=i+2;
            else rk[I]=rk[v[i-1]];
        }
    }
    rk[x]=1;
    //cout<<x<<":";
    for(int i=1;i<=n;i++){
       // cout<<rk[i]<<" ";
        f[x][i]=rk[i];
    }
    //cout<<endl;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(c>2){
    for(int i=1;i<=n;i++){
        solve(i);
    }}
    int m;
    cin>>m;
    for(int i=1;i<=m;i++){
        int ox,oy,x,y,r;
        cin>>x>>y>>ox>>oy>>r;
        vector<int>X;
        vector<int>Y;
        vector<int>v;
        if(c==2){
            cout<<(x==y)<<endl;
            continue;
        }
        if(ox||oy){
            int X=x,Y=y;
            v.push_back(X),v.push_back(Y);
            while(X!=Y){
                if(de[X]>de[Y])X=Fa[X],v.push_back(X);
                else Y=Fa[Y],v.push_back(Y);
            }
            v.pop_back();
        }
        if(ox)X=v;
        else X.push_back(x);
        if(oy)Y=v;
        else Y.push_back(y);
        int sum=0;
        for(int i=0;i<X.size();i++){
            for(int j=0;j<Y.size();j++){
                //cout<<X[i]<<" "<<Y[j]<<endl;
                if(c>=3)sum+=f[X[i]][Y[j]]<=r;
                else{
                    if(r==1){
                        sum+=(X[i]==Y[j]);
                    }else{
                        sum++;
                    }
                }
            }
        }
        cout<<sum<<endl;
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
