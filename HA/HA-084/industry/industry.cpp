#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e3+5,M=1e5+5;
int id,n,m,mk[M],qq[N][N],fa[M],dep[M],nw=2;
vector<int>p[M];
vector<int>jl[M];
bool cmp(int a,int b){
    if(qq[a][b]>=nw)return qq[a][b]-nw;
    if(qq[b][a]>=nw)return qq[b][a]-nw^1;
    for(int i=0;i<min(jl[a].size(),jl[b].size());i++){
        if(cmp(jl[a][i],jl[b][i]))return (qq[a][b]=nw+1)-nw;
        if(cmp(jl[b][i],jl[a][i]))return (qq[a][b]=nw)-nw;
    }
    return (qq[a][b]=nw+(jl[a].size()>jl[b].size()))-nw;
}
void dfs(int x){
    mk[x]=1;
    jl[x].clear();
    for(auto c:p[x]){
        if(mk[c])continue;
        fa[c]=x;
        dep[c]=dep[x]+1;
        dfs(c);
        jl[x].push_back(c);
    }
    if(n<=2000)sort(jl[x].begin(),jl[x].end(),cmp);
    mk[x]=0;
}
vector<int>gets(int x,int y){
    vector<int>rs;
    if(dep[x]>dep[y])swap(x,y);
    while(dep[y]>dep[x]){
        rs.push_back(y);
        y=fa[y];
    }
    while(x!=y){
        rs.push_back(x);
        rs.push_back(y);
        x=fa[x];y=fa[y];
    }
    rs.push_back(x);
    return rs;
}
int solve(int x,int y){
    if(p[x].size()==1){
        if(p[y].size()==1){
            if(x!=y)return 3;
            return 1;
        }else{
            return 2;
        }
    }else{
        if(p[y].size()==1)return 2;
        return 1;
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>id>>n;
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        p[x].push_back(y);
        p[y].push_back(x);
    }
    dfs(1);
    cin>>m;
    while(m--){
        int s,t,o1,o2,r;
        cin>>s>>t>>o1>>o2>>r;
        if(n<=2000){
            nw+=2;
            dfs(s);
            int res=0;
            for(int i=1;i<=n;i++){
                if(cmp(i,t))res++;
            }
            cout<<(res+1<=r)<<"\n";
        }else{
            vector<int>q1,q2;
            if(o1)q1=gets(s,t);
            else q1={s};
            if(o2)q2=gets(s,t);
            else q2={t};
            int res=0;
            for(auto c:q1){
                for(auto d:q2){
                    res+=solve(c,d)<=r;
                }
            }
            cout<<res<<"\n";
        }
    }
    cerr<<clock()*1.0/CLOCKS_PER_SEC<<endl;
}