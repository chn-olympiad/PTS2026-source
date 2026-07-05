#include<iostream>
#include<queue>
#include<vector>
#include "starmap.h"
#define ls (x<<1)
#define rs (x<<1|1)
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
using namespace std;
const int maxn=505;
int d[maxn],ic;
bool mp[maxn][maxn],inq[maxn];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    rep(v1,1,n){
        rep(v2,1,n)mp[v1][v2]=false;
        mp[v1][v1]=true;
        inq[v1]=d[v1]=0;
    }
    rep(v1,1,m){
        mp[u[v1-1]][v[v1-1]]=mp[v[v1-1]][u[v1-1]]=true;
        d[u[v1-1]]++;
        d[v[v1-1]]++;
    }
    if(k==2){
        report(n*(n-1)/2);
        rep(v1,1,n)rep(v2,v1+1,n)if(!mp[v1][v2])invert({v1,v2});
    }
    else if(k==3){
        int ans=n*(n-1);
        queue<int> q;
        rep(v1,1,n){
            if((d[v1]^(n-1))&1)ans--;
            if(d[v1]<n-2){
                q.push(v1);
                inq[v1]=true;
            }
        }
        report(ans/2);
        int cnt=0;
        while(!q.empty()){
            int x=q.front();
            q.pop();
            inq[x]=false;
            // cout<<(++cnt)<<' '<<p<<' '<<n<<' '<<d[x]<<endl;
            bool flag=false;
            rep(v1,1,n)if(!mp[x][v1]){
                rep(v2,v1+1,n)if(!mp[x][v2]){
                    invert({x,v1,v2});
                    d[x]+=2;
                    mp[x][v1]=mp[v1][x]=mp[x][v2]=mp[v2][x]=true;
                    mp[v1][v2]^=1;
                    mp[v2][v1]^=1;
                    if(!mp[v1][v2]){
                        d[v1]--;
                        d[v2]--;
                    }
                    else{
                        d[v1]++;
                        d[v2]++;
                    }
                    if((++d[v1])<n-2&&!inq[v1]){
                        q.push(v1);
                        inq[v1]=true;
                    }
                    if((++d[v2])<n-2&&!inq[v2]){
                        q.push(v2);
                        inq[v2]=true;
                    }
                    flag=true;
                    break;
                }
                break;
            }
            // cout<<flag<<endl;
            if(d[x]<n-2){
                inq[x]=true;
                q.push(x);
            }
        }
    }
}