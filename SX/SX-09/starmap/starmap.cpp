#include<bits/stdc++.h>
#include "starmap.h"
#define N 510
using namespace std;
int c,t;
void init(int x,int y){
    c=x,t=y;
    return;
}
bool f[N][N];
int n,ans;
namespace _1_{
    int popc[1<<18];
    vector<int> opt;
    bool check(int s){
        int cnt=0;
        for(int i=1;i<=n;++i){
            if(!(s>>(i-1)&1)) continue;
            for(int j=1;j<=n;++j){
                if(!(s>>(j-1)&1)||i==j) continue;
                if(f[i][j]) cnt++;
                else cnt--;
            }
        }
        return (cnt<0);
    }
    void modify(int s){
        for(int i=1;i<=n;++i){
            if(!(s>>(i-1)&1)) continue;
            for(int j=1;j<=n;++j){
                if(!(s>>(j-1)&1)||i==j) continue;
                if(f[i][j]){
                    f[i][j]=0;
                    ans--;
                }else{
                    f[i][j]=1;
                    ans++;
                }
            }
        }
    }
}
void starmap(int x,int m,int k,int p,vector<int> u,vector<int> v){
    n=x;
    if(c<=4){
        using namespace _1_;
        opt.clear();
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j) f[i][j]=0;
        }
        for(int i=1;i<1<<18;++i) popc[i]=popc[i>>1]+(i&1);
        ans=0;
        for(int i=0;i<m;++i){
            f[u[i]][v[i]]=f[v[i]][u[i]]=1;
            ans+=2;
        }
        for(int tim=1;tim<=p;++tim){
            int res=-1;
            for(int i=0;i<1<<n;++i){
                if(popc[i]!=k) continue;
                if(!check(i)) continue;
                res=i;
                break;
            }
            if(res==-1) break;
            modify(res);
            opt.push_back(res);
        }
        report(ans/2);
        for(int s:opt){
            vector<int> tmp;
            for(int i=1;i<=n;++i) if(s>>(i-1)&1) tmp.push_back(i);
            invert(tmp);
        }
    }else{
        report(n*(n-1)/2);
    }
}