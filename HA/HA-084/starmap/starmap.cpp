#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define ull unsigned long long
const int N=505,T=10;
void init(int c, int t) {
    return;
}
int rs[N][N],p[N][N],g[N][N],n,m,k;
vector<vector<int> >qq;
ull h[N];
unordered_map<ull,int>rr;
unordered_map<ull,vector<int> >dy;
void adds(vector<int>q){
    ull tmp=0;
    for(auto c:q)tmp^=h[c];
    rr[tmp]^=1;
    if(!dy.count(tmp))dy[tmp]=q;
}
vector<vector<int> >qqq;
void addd(int a,int x,int b,int y){
    // if(k>n-4)return;
    vector<int>q;
    for(int i=1;i<=n&&q.size()<k-2;i++){
        if(i==a||i==b||i==x||i==y)continue;
        q.push_back(i);
    }
    q.push_back(a);
    q.push_back(x);
    adds(q);
    q.pop_back();
    q.push_back(y);
    adds(q);
    q.pop_back();
    q.pop_back();
    q.push_back(b);
    q.push_back(x);
    adds(q);
    q.pop_back();
    q.push_back(y);
    adds(q);
}
void add(int a,int x,int b,int y){
    qqq.push_back({a,x,b,y});
    rs[a][x]^=1;
    rs[a][y]^=1;
    rs[b][x]^=1;
    rs[b][y]^=1;
    p[a][x]^=1;p[x][a]^=1;
    p[b][x]^=1;p[x][b]^=1;
    p[a][y]^=1;p[y][a]^=1;
    p[b][y]^=1;p[y][b]^=1;
}
void solve(int x,int y,int z){
    int tmp=0;
    for(int j=1;j<=n;j++){
        if(p[x][j]){
            tmp=j;
            break;
        }
    }
    add(x,y,tmp,z);
}
int ds(int x){
    int res=0;
    for(int i=1;i<=n;i++)res+=p[x][i];
    return res;
}
void adds2(int a,int b,int c,int d){
    // if(k>n-4)return;
    vector<int>q;
    for(int i=1;i<=n&&q.size()<k-2;i++){
        if(i==a||i==b||i==c||i==d)continue;
        q.push_back(i);
    }
    q.push_back(a);
    q.push_back(b);
    adds(q);
    q.pop_back();
    q.pop_back();
    q.push_back(c);
    q.push_back(d);
    adds(q);
    q.pop_back();
    q.pop_back();
    for(int i=0;i<q.size();i+=2){
        addd(a,q[i],b,q[i+1]);
        addd(c,q[i],d,q[i+1]);
    }
}
vector<vector<int> >jjj;
void add2(int a,int b,int c,int d){
    jjj.push_back({a,b,c,d});
    p[a][b]^=1;
    p[b][a]^=1;
    p[c][d]^=1;
    p[d][c]^=1;
}
bool solve(){
        int sl=0,oks=0;
        for(int i=3;i<=n;i++){
            vector<int>jl;
            for(int j=3;j<=n;j++){
                if(p[i][j]){
                    add(i,j,1,2);
                }
            }
        }
        vector<int>q;
        for(int i=3;i<=n;i++){
            if(ds(i)>1)q.push_back(i);
        }
        while(q.size()>1){
            int x=q.back();
            q.pop_back();
            int y=q.back();
            q.pop_back();
            add(1,x,2,y);
        }
        vector<int>q1,q2;
        for(int i=3;i<=n;i++){
            if(p[i][1]&&!p[i][2])q1.push_back(i);
            if(p[i][2]&&!p[i][1])q2.push_back(i);
        }
        if(q.size()&&q1.size()){
            add(q1.back(),1,q[0],2);
            q2.push_back(q1.back());
            q1.pop_back();
        }else if(q.size()&&q2.size()){
            add(q2.back(),2,q[0],1);
            q1.push_back(q2.back());
            q2.pop_back();
        }else if(q.size()&&p[1][2]){
            int op=0;
            for(int i=3;i<=n;i++){
                for(int j=i+1;j<=n;j++){
                    if(i==q[0]||j==q[0])continue;
                    if(!p[i][j])continue;
                    add(1,2,i,j);
                    add(i,2,q[0],1);
                    op=1;
                    break;
                }
                if(!op)break;
            }
        }
        q1.clear();
        q2.clear();
        for(int i=3;i<=n;i++){
            if(p[i][1]&&!p[i][2])q1.push_back(i);
            if(p[i][2]&&!p[i][1])q2.push_back(i);
        }
        while(q1.size()&&q2.size()){
            add(q1.back(),1,2,q2.back());
            q1.pop_back();
            q2.pop_back();
        }
        q.clear();
        int rt=0;
        if(q1.size()){
            q=q1;
            if(p[1][2])q.push_back(2);
            rt=1;
        }else if(q2.size()){
            q=q2;
            if(p[1][2])q.push_back(1);
            rt=2;
        }
        if(rt){
            while(q.size()>=4){
                int a=q.back();
                q.pop_back();
                int b=q.back();
                q.pop_back();
                int c=q.back();
                q.pop_back();
                int d=q.back();
                q.pop_back();
                add(a,b,c,rt);
                add(a,b,rt,d);
            }
        }
        if(k&1){
        oks=1;
        for(int i=1;i<=n;i++){
            if(ds(i)>1)oks=0;
        }
        if(!oks)return 0;
        }
    if(k&1^1){
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!p[i][j])continue;
                for(int k=1;k<=n;k++){
                    if(k==i||k==j)continue;
                    for(int t=k+1;t<=n;t++){
                        if(t==i||t==j)continue;
                        if(!p[k][t])continue;
                        add2(i,j,k,t);
                    }
                }
            }
        }
        for(int i=1;i<=n;i++){
            if(ds(i)>2){
                int a=0,b=0;
                for(int j=1;j<=n;j++){
                    if(i==j)continue;
                    if(!a)a=j;
                    else{
                        b=j;
                        break;
                    }
                }
                for(int j=1;j<=n;j++){
                    if(i==j)continue;
                    if(j==a||j==b)continue;
                    if(p[i][j]){
                        add2(i,j,a,b);
                    }
                }
            }
        }
        for(int i=1;i<=n;i++){
            if(ds(i)>1)
            for(int j=1;j<=n;j++){
                for(int k=j+1;k<=n;k++){
                    if(!p[i][j])continue;
                    if(!p[i][k])continue;
                    for(int t=1;t<=n;t++){
                        if(i==t||j==t)continue;
                        if(k==t)continue;
                        for(int u=t+1;u<=n;u++){
                            if(i==u||j==u||k==u)continue;
                            if(p[t][u])continue;
                            add2(i,k,t,u);
                            add2(i,j,t,u);
                        }
                    }
                }
            }
        }
        int ans=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++)ans+=p[i][j]^1;
        }
        int res;
        if(k%4==0)res=n*(n-1)/2-(n*(n-1)/2-m&1);
        else res=n*(n-1)/2;
        return ans==res;
    }
    return 1;
}
void go(vector<int>q){
    for(int i=0;i<q.size();i++){
        for(int j=i+1;j<q.size();j++){
            g[q[i]][q[j]]^=1;
            g[q[j]][q[i]]^=1;
        }
    }
}
mt19937 rnd(0);
void starmap(int nn, int mm, int kk, int mxs,vector<int> u,vector<int>v){
    n=nn;m=mm;k=kk;
    for(int i=1;i<=n;i++)h[i]=1ll*rnd()<<30^rnd();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(i!=j)p[i][j]=1;
        }
    }
    for(int i=0;i<m;i++){
        p[u[i]][v[i]]=0;
        p[v[i]][u[i]]=0;
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(p[i][j]){
                    invert({i,j});
                }
            }
        }
        return;
    }
    qq.clear();
    memcpy(g,p,sizeof(g));
    for(int i=1;i<=T;i++){
        rr.clear();dy.clear();
        qqq.clear();jjj.clear();
        memset(rs,0,sizeof(rs));
        memcpy(p,g,sizeof(p));
        int op=solve();
        if(op||i==T)break;
        qq.push_back(vector<int>());
        vector<int>jj;
        for(int j=1;j<=n;j++)jj.push_back(j);
        random_shuffle(jj.begin(),jj.end());
        for(int j=1;j<=k;j++){
            qq.back().push_back(jj[j-1]);
        }
        go(qq.back());
    }
    // cerr<<jjj.size()<<endl;
    for(auto c:qqq){
        addd(c[0],c[1],c[2],c[3]);
    }
    for(auto c:jjj){
        adds2(c[0],c[1],c[2],c[3]);
    }
    int res=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            res+=p[i][j]^1;
        }
    }
    if(k&1^1){
        if(k%4==0)res=n*(n-1)/2-(n*(n-1)/2-m&1);
        else res=n*(n-1)/2;
    }
    report(res);
    int sls=0;
    for(auto c:qq)invert(c),sls++;
    for(auto [x,y]:rr){
        if(y){
            sls++;
            if(sls>mxs)break;
            invert(dy[x]);
        }
    }
    //  cerr<<sls<<" "<<mxs<<endl;
   // cerr<<n<<" "<<k<<" "<<sls<<"-"<<n*(n-1)/2<<endl;
}
