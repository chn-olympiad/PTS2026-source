#include<cstdio>
#include<cmath>
#include<algorithm>
#include<vector>
#include<random>
#include"starmap.h"
#define ran(l,r) uniform_int_distribution<>(l,r)(rnd)
using namespace std;

void report(int c);
void invert(vector<int> s);
int cxk;
mt19937 rnd(random_device{}());
void init(int c,int t) {cxk=c;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    vector<int> deg(n+2);
    vector<vector<bool>> g(n+2,vector<bool>(n+2));
    for(int i=0;i<m;i++) {
        g[u[i]][v[i]]=g[v[i]][u[i]]=1,deg[u[i]]++,deg[v[i]]++;
    }
    int ans=n*(n-1)/2,c=0;
    if(k%2==1) {
        for(int i=1;i<=n;i++) c+=((n-1-deg[i])%2==1);
        ans-=c/2;
    }
    if((k*(k-1)/2)%2==0) {
        int s=ans*2;
        for(int i=1;i<=n;i++) s-=deg[i];
        if(s%4==2) {
            ans-=k&1&&c==0?3:1;
        }
    }
    report(ans);
    auto Invert=[&](vector<int> s,bool f)->void {
        // for(auto u:s) printf("%d ",u);
        // puts("");
        for(int i=0;i<k;i++) {
            for(int j=i+1;j<k;j++) {
                int x=s[i],y=s[j];
                if(g[x][y])
                    g[x][y]=g[y][x]=0,deg[x]--,deg[y]--;
                else
                    g[x][y]=g[y][x]=1,deg[x]++,deg[y]++;
            }
        }
        if(f) invert(s);
    };
    if(cxk<=4) {
        auto get=[&]()->vector<int> {
            vector<int> res;
            vector<bool> vis(n+2);
            for(int i=1;i<=k;i++) {
                gen:int x=ran(1,n);
                if(vis[x]) goto gen;
                res.push_back(x),vis[x]=1;
            }
            return res;
        };
        auto count=[&]()->int {
            int res=0;
            for(int i=1;i<=n;i++) res+=deg[i];
            return res;
        };
        int las=count(); double t=20;
        for(int i=1,c=0;i<=10000&&c<p;i++,t*=0.995) {
            auto F=get(); Invert(F,0);
            int cur=count();
            if(cur>las||uniform_real_distribution<>(0,1)(rnd)<exp((cur-las)/t)) {
                // printf("%d\n",cur);
                invert(F),las=cur,c++;
                if(cur/2==ans) break;
            } else {
                Invert(F,0);
            }
        }
        return;
    }
    if(cxk>=5&&cxk<=7) {
        while(1) {
            bool flag=0;
            for(int i=1;i<=n;i++) {
                if(deg[i]<=n-3) {
                    int u=0,v=0;
                    for(int j=1;j<=n;j++) if(j!=i) {
                        if(!g[i][j]) {
                            if(!u) u=j; else if(!v) v=j;
                        }
                    }
                    Invert(vector<int>{i,u,v},1),flag=1;
                    break;
                }
            }
            if(!flag) break;
        }
        return;
    }
}