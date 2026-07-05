#include<bits/stdc++.h>
#include"starmap.h"
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 505
using namespace std;
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int add(int x,int y){return x+y>=Mod?x+y-Mod:x+y;}
int del(int x,int y){return add(x,Mod-y);}
int mul(int x,int y){return ((ll)x*y)%Mod;}
void Add(int &x,int y){x=add(x,y);}
void Del(int &x,int y){x=del(x,y);}
void Mul(int &x,int y){x=mul(x,y);}
int cid,T,n,k,m,ans,cnt;
vector<int>Ans;
vector<bitset<N>>vec;
vector<pair<int,int>>e;
vector<vector<int>>cho;
map<pair<vector<vector<int>>,int>,bool>mp;
bool check(int x,int base){return x>>base&1;}
vector<vector<int>>get(vector<bitset<N>>vec){
    vector<vector<int>>vis(n,vector<int>(n,0));
    for(int i=0;i<n;++i){
        for(int j=0;j<n;++j){
            if(i==j) continue;
            vis[i][j]=vec[i][j];
        }
    }
    return vis;
}
int getans(vector<bitset<N>>now){
    int res=0;
    for(int i=0;i<n;++i){
        now[i][i]=0;
        res+=now[i].count();
    }
    return res/2;
}
void work(){
    cho.clear();
    for(int s=0;s<(1<<n);++s){
        if(__builtin_popcount(s)!=k) continue;
        vector<int>tmp;
        for(int i=0;i<n;++i) if(check(s,i)) tmp.push_back(i);
        cho.push_back(tmp);
    }
}
void Dfs(int x,vector<bitset<N>>now,vector<int>c){
    if(mp[{get(now),x}]) return;
    mp[{get(now),x}]=true;
    if(x==m){
        int res=getans(now);
        if(res>ans) ans=res,Ans=c;
        return;
    }
    bitset<N>tmp;tmp.reset();
    for(int i:cho[x]) tmp[i]=true;
    Dfs(x+1,now,c);
    int res=getans(now);
    for(int i:cho[x]) now[i]^=tmp;
    int nxt=getans(now);
    c.push_back(x);
    if(nxt>res) Dfs(x+1,now,c);
    for(int i:cho[x]) now[i]^=tmp;
}
void init(int c,int t){
    cid=c,T=t;
    return;
}
void starmap(int nn,int M,int K,int P,vector<int>u,vector<int>v){
    n=nn,k=K;
    vector<bitset<N>>vec(n);
    bitset<N>tmp;tmp.reset();
    for(int i=0;i<n;++i) tmp[i]=1;
    for(int i=0;i<n;++i) vec[i].reset();
    if(k==3){
        int ans=0;
        vector<vector<int>>Ans;
        for(int i=0;i<M;++i){
            --u[i],--v[i];
            vec[u[i]][v[i]]=vec[v[i]][u[i]]=1;
        }
        for(int x=0;x<n;++x){
            for(int y=0;y<n;++y){
                if(x==y) continue;
                bitset<N>t=((~vec[x])&(~vec[y]))&tmp;
                for(int z=0;z<n;++z){
                    if(x==z || y==z || !t[z]) continue;
                    vec[x][z]=!vec[x][z],vec[z][x]=!vec[z][x];
                    vec[y][z]=!vec[y][z],vec[z][y]=!vec[z][y];
                    vec[x][y]=!vec[x][y],vec[y][x]=!vec[y][x];
                    Ans.push_back(vector<int>{x+1,y+1,z+1});
                }
                if(!vec[x][y]){
                    for(int z=0;z<n;++z){
                        if(x==z || y==z) continue;
                        if(vec[x][z] && vec[y][z]) continue;
                        vec[x][y]=!vec[x][y],vec[y][x]=!vec[y][x];
                        vec[x][z]=!vec[x][z],vec[z][x]=!vec[z][x];
                        vec[y][z]=!vec[y][z],vec[z][y]=!vec[z][y];
                        Ans.push_back(vector<int>{x+1,y+1,z+1});
                        break;
                    }
                }
            }
        }
        for(int x=0;x<n;++x) for(int y=x+1;y<n;++y) if(vec[x][y]) ++ans;
        report(ans);
        for(vector<int>v:Ans) invert(v);
        // printf("%d\n",ans);
        // for(vector<int>v:Ans){
        //     for(int i:v) printf("%d ",i);
        //     puts("");
        // }
    }
    else{
        work(),m=cho.size(),vec.resize(n);
        for(int i=0;i<n;++i) vec[i].reset();
        for(int i=0;i<M;++i) vec[u[i]][v[i]]=vec[v[i]][u[i]]=1;
        ans=0,Ans.clear(),Dfs(0,vec,{});
        report(ans);
        for(int i:Ans){
            vector<int>tmp;
            for(int j:cho[i]) tmp.push_back(j+1);
            invert(tmp);
        }
    }
}
// int main(){
//     starmap(6,1,3,20,{1},{2});
//     return 0;
// }