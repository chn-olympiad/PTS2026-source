#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
int c,n,q;
vector<int> e[100005];
int fa[100005][20],Dep[100005];
void dfs_(int x,int f){
    fa[x][0]=f;
    for(auto v:e[x]){
        if(v==f)continue;
        Dep[v]=Dep[x]+1;
        dfs_(v,x);
    }
}
int lca(int x,int y){
    if(Dep[x]<Dep[y])swap(x,y);
    int dif=Dep[x]-Dep[y];
    for(int i=0;i<20;i++)if(dif&(1<<i))x=fa[x][i];
    if(x==y)return x;
    for(int i=19;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
vector<int> vct[2005],rv[2005];
int f[2005][2005];
void get(int x,int f){
    vct[x].push_back(1);
    for(auto v:e[x]){
        if(v==f)continue;
        get(v,x);
        for(auto it:vct[v])vct[x].push_back(it+1);
    }
}
int Fa[2005];
int dep[2005],mx[2005],rk[2005];
vector<int> sub[2005];
void dfs(int x,int f){
    mx[x]=dep[x];Fa[x]=f;//sub[x].push_back(x);
    for(auto v:e[x]){
        if(v==f)continue;
        dep[v]=dep[x]+1;
        dfs(v,x);
        //for(auto it:sub[v])sub[x].push_back(it);
        mx[x]=max(mx[x],mx[v]);
    }
}
int cnt[2005];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    c=read(),n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        e[u].push_back(v),e[v].push_back(u);
    }
    if(c==1){
        int rt=-1;
        for(int i=1;i<=n;i++)if((int)e[i].size()==n-1)rt=i;
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            vector<int> vcs,vct;
            vcs.push_back(s);
            vct.push_back(t);
            vector<int> pth;
            if(s==t){
                pth.push_back(s);
            }
            else if(s!=rt&&t!=rt){
                pth.push_back(s),pth.push_back(t),pth.push_back(rt);
            }
            else{
                pth.push_back(s),pth.push_back(t);
            }
            if(ox)vcs=pth;
            if(oy)vct=pth;
            int res=0;
            for(auto x:vcs){
                for(auto y:vct){
                    //f(x,y)<=r?
                    if(x==y){
                        res++;
                    }
                    else if(x==rt){
                        res+=(r>=2);
                    }
                    else if(y==rt){
                        res+=(r>=2);
                    }
                    else{
                        res+=(r>=3);
                    }
                }
            }
            cout<<res<<"\n";
        }
    }
    if(c==2){
        q=read();
        dfs_(1,0);
        for(int i=1;i<20;i++)for(int j=1;j<=n;j++)fa[j][i]=fa[fa[j][i-1]][i-1];
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(ox==0&&oy==0){
                cout<<(s==t)<<"\n";
            }
            else if(ox==0&&oy==1){
                cout<<1<<"\n";
            }
            else if(ox==1&&oy==0){
                cout<<1<<"\n";
            }
            else{
                cout<<Dep[s]+Dep[t]-2*Dep[lca(s,t)]+1<<"\n";
            }
        }
        return 0;
    }
    if(c==5||c==6||c==7||c==8){
        for(int x=1;x<=n;x++){
            for(int y=1;y<=n;y++)dep[y]=mx[y]=0,vct[y].clear(),Fa[y]=0,rk[y]=0,rv[y].clear();//,sub[y].clear();
            dfs(x,0);
            for(int y=1;y<=n;y++)vct[mx[y]-dep[y]+1].push_back(y);
            int now=1;
            for(auto v:vct[1])f[x][v]=1,rk[v]=1;
            for(int y=2;y<=n;y++){
                if(vct[y].empty())break;
                for(auto it:vct[y]){
                    for(auto x:e[it])if(x!=Fa[it])rv[it].push_back(rk[x]);
                    rv[it].push_back(0);
                    sort(rv[it].begin(),rv[it].end(),greater<int>());
                }
                sort(vct[y].begin(),vct[y].end(),[&](int x,int y){
                    for(int z=0;z<min((int)rv[x].size(),(int)rv[y].size());z++){
                        if(rv[x][z]<rv[y][z])return (bool)1;
                        if(rv[x][z]>rv[y][z])return (bool)0;
                    }
                    return (int)rv[x].size()<(int)rv[y].size();
                });
                now++;
                rk[vct[y][0]]=now;f[x][vct[y][0]]=now;
                for(int i=1;i<(int)vct[y].size();i++){
                    rk[vct[y][i]]=rk[vct[y][i-1]]+1;f[x][vct[y][i]]=rk[vct[y][i]];
                    bool eq=(int)rv[vct[y][i-1]].size()==(int)rv[vct[y][i]].size();
                    if(!eq)continue;
                    for(int z=0;z<(int)rv[vct[y][i-1]].size();z++)eq&=rv[vct[y][i-1]][z]==rv[vct[y][i]][z];
                    if(eq)rk[vct[y][i]]--,f[x][vct[y][i]]--;
                }
                now=rk[vct[y].back()];
            }
            int mx=*max_element(f[x]+1,f[x]+n+1);
            for(int y=1;y<=n;y++)f[x][y]=mx-f[x][y]+1;
            for(int y=1;y<=n;y++)cnt[y]=0;
            for(int y=1;y<=n;y++)cnt[f[x][y]]++;
            for(int y=n-1;y>=1;y--)cnt[y]+=cnt[y+1];
            for(int y=1;y<=n;y++){
                f[x][y]=1+n-cnt[f[x][y]];
            }
            //cout<<"\n";
        }
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            cout<<(f[s][t]<=r)<<"\n";
        }
        return 0;
    }
    return 0;
}
/*
g++ -std=c++14 -O2 -Wall -Wextra -Wshadow -fsanitize=address,undefined industry.cpp -o industry
time ./industry
*/