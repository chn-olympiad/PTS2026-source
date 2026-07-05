#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int opt,n,in[N],m;
vector<int> g[N];
int dfn[N],p1,rnk[N],dep[N];
int st[N][21],lg[N];
void dfs(int x,int fa){
    dep[x]=dep[fa]+1;
    rnk[dfn[x]=++p1]=x;
    st[dfn[x]][0]=dfn[fa];
    for(int v:g[x]){
        if(v==fa) continue;
        dfs(v,x);
    }
}
int lca(int x,int y){
    if(x==y) return x;
    x=dfn[x],y=dfn[y];
    if(x>y) swap(x,y);
    int lc=lg[y-x];
    return rnk[min(st[x+1][lc],st[y-(1<<lc)+1][lc])];
}
int dist(int x,int y){
    int lc=lca(x,y);
    return dep[x]+dep[y]-2*dep[lc]+1;
}
int f[3010][3010];
string up[3010];
vector<string> res;
void push(int x,int fa){
    res.push_back(up[x]);
    for(int v:g[x]){
        if(v==fa) continue;
        push(v,x);
    }
}
void get(int x,int fa){
    up[x]="";
    for(int v:g[x]){
        if(v==fa) continue;
        get(v,x);
    }
    res.clear();
    for(int v:g[x]){
        if(v==fa) continue;
        push(v,x);
    }
    sort(res.begin(),res.end(),[&](string x,string y){return x>y;});
    up[x]='B';
    for(auto v:res) up[x]+=v;
    up[x]+='A';
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>opt>>n;
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        in[x]++,in[y]++;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    int ip=1;
    for(int i=1;i<=n;i++) if(in[i]>in[ip]) ip=i;
    cin>>m;
    if(opt==1){
        while(m--){
            int x,y,t1,t2,r;
            cin>>x>>y>>t1>>t2>>r;
            if(y==ip) swap(x,y),swap(t1,t2);
            int ans=0;
            if(t1==0&&t2==0){
                if(x==ip&&y==ip){
                    ans++;
                }else if(x==ip){
                    ans+=2<=r;
                }else{
                    ans+=3<=r;
                }
            }
            if(t1==1&&t2==0){
                if(x==ip&&y==ip){
                    ans++;
                }else if(x==ip){
                    ans+=(2<=r)+1;
                }else{
                    ans+=(3<=r)+(2<=r)+1;
                }
            }
            if(t1==0&&t2==1){
                if(x==ip&&y==ip){
                    ans++;
                }else if(x==ip){
                    ans+=(2<=r)+1;
                }else{
                    ans+=(3<=r)+(2<=r)+1;
                }
            }
            if(t1==1&&t2==1){
                if(x==ip&&y==ip){
                    ans++;
                }else if(x==ip){
                    ans+=(2<=r)*2+2;
                }else{
                    ans+=(3<=r)*2+(2<=r)*4+3;
                }
            }
            cout<<ans<<"\n";
        }
        return 0;
    }
    if(opt==2){
        dfs(1,0);
        for(int i=2;i<=n;i++) lg[i]=lg[i>>1]+1;
        for(int j=1;j<=20;j++){
            for(int i=1;i+(1<<j)-1<=n;i++){
                st[i][j]=min(st[i][j-1],st[i+(1<<j-1)][j-1]);
            }
        }
        while(m--){
            int x,y,t1,t2,r;
            cin>>x>>y>>t1>>t2>>r;
            int len=dist(x,y),ans;
            if(t1==1&&t2==1) ans=len;
            else if(t1==0&&t2==0) ans=(x==y);
            else ans=1;
            cout<<ans<<"\n";
        }
        return 0;
    }
    for(int i=1;i<=n;i++){
        get(i,0);
        for(int i=1;i<=n;i++) lg[i]=i;
        sort(lg+1,lg+1+n,[&](int x,int y){return up[x]>up[y];});
        for(int j=1;j<=n;j++) f[i][lg[j]]=j;
    }
    while(m--){
        int x,y,t1,t2,r;
        cin>>x>>y>>t1>>t2>>r;
        cout<<(f[x][y]<=r)<<"\n";
    }
    return 0;
}