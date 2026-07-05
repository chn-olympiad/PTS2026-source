#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int c,t;
void init(int c,int t){
    ::c=c,::t=t;
    return;
}
int get(vector<vector<int>>a,int n){
    int ans=0;
    for(int i=1;i<=n;i++)for(int j=1;j<i;j++)ans+=a[i][j];
    return ans;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    vector<vector<int>>a(n+1,vector<int>(n+1,0));
    vector<int>deg(n+1);
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=a[v[i]][u[i]]=1;
        deg[u[i]]++,deg[v[i]]++;
    }
    if(c>=5&&c<=7){
        vector<vector<int>>op;
        auto work=[&](int x,int y,int z)->void{
            deg[x]-=a[x][y]+a[x][z];
            deg[y]-=a[y][x]+a[y][z];
            deg[z]-=a[z][x]+a[z][y];
            a[x][y]^=1,a[y][x]^=1,a[x][z]^=1,a[z][x]^=1,a[y][z]^=1,a[z][y]^=1;
            deg[x]+=a[x][y]+a[x][z];
            deg[y]+=a[y][x]+a[y][z];
            deg[z]+=a[z][x]+a[z][y];
            op.push_back(vector<int>{x,y,z});
        };
        while(1){
            int fd=0;
            for(int i=1;i<=n;i++){
                if(deg[i]<n-2){
                    fd=1;
                    vector<int>tmp;
                    for(int j=1;j<=n;j++)if(j!=i&&!a[i][j]){
                        tmp.push_back(j);
                    }
                    work(i,tmp[0],tmp[1]);
                    break;
                }
            }
            if(!fd)break;
        }
        int ans=0;
        for(int i=1;i<=n;i++)ans+=deg[i];
        ans>>=1;
        report(ans);
        for(int i=0;i<op.size();i++){
            invert(op[i]);
        }
        return;
    }
    vector<vector<int>>op;
    srand(998244353);
    double T=0.7,det=0.9;
    for(int i=1;i<=p*2;i++){
        vector<int>res(n+1);
        for(int i=1;i<=n;i++)res[i]=i;
        vector<int>deg(n+1);
        for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)deg[i]+=a[i][j];
        sort(res.begin()+1,res.end(),[&](int x,int y){return deg[x]<deg[y];});
        for(int i=1;i<=5;i++){
            int x=rand()%n+1,y=rand()%n+1;
            swap(res[x],res[y]);
        }
        vector<int>chs(k);
        for(int i=1;i<=k;i++){
            chs[i-1]=res[i];
        }
        auto na=a;
        int ans=get(a,n);
        for(int i=0;i<k;i++)for(int j=0;j<i;j++){
            int x=chs[i],y=chs[j];
            na[x][y]^=1,na[y][x]^=1;
        }
        int nans=get(na,n);
        if(nans>ans||1.*nans/ans>1-T)a=na,op.push_back(chs);
        T*=det;
    }
    int ans=get(a,n);
    report(ans);
    if(op.size()<=p)for(int i=0;i<op.size();i++)invert(op[i]);
}