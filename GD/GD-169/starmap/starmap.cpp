#include"starmap.h"
#include<algorithm>
#include<vector>
using namespace std;
int id;
int n,m,k,z,x,s,p;
int deg[505];
bool bz[505];
int em,e[500*500*2],nx[500*500*2],lt[500];
void in(int xx,int yy){
    e[++em]=yy,nx[em]=lt[xx],lt[xx]=em;
    return ;
}
void init(int c,int t){
    id=c;
    return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    //starmap
    for(int i=1;i<=n;i++) deg[i]=n-1;
    for(int i=1;i<=n;i++) lt[i]=0;
    em=0;
    for(int i=0;i<m;i++){
        deg[u[i]]--,deg[v[i]]--;
        in(u[i],v[i]),in(v[i],u[i]);
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++) bz[j]=0;
            for(int j=lt[i];j!=0;j=nx[j]){
                bz[e[j]]=1;
            }
            for(int j=i+1;j<=n;j++){
                if(bz[j]==0)
                    invert(vector<int>{i,j});
            }
        }
        return ;
    }
    if(k&1){
        int ans=0;
        for(int i=1;i<=n;i++){
            if(deg[i]&1) ans++;
        }
        report(n*(n-1)/2-ans/2);
    }
    else report(n*(n-1)/2);
    return ;
}
