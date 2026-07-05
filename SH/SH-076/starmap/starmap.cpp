#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
//#define int long long
int cc,tt;
void init(int c, int t){
    cc=c,tt=t;
    return ;
}
const int N=5e2+10;
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    int deg[N];
    for(int i=1;i<=n;i++)deg[i]=0;
    for(int i=0;i<m;i++){
        deg[u[i]]++;
        deg[v[i]]++;
    }
    bool mp[N][N];
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            mp[i][j]=0;
        }
    }
    for(int i=0;i<m;i++){
        mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    }
    if(k==3){
        int ans=0;
        for(int i=1;i<=n;i++){
            if((deg[i]^n)%2==0){
                ans+=n-2;
            }else {
                ans+=n-1;
            }
        }
        ans/=2;
        report(ans);
        
        for(int i=1;i<=n;i++){
            int lst=0;
            for(int j=1;j<=n;j++){
                if(i==j)continue;
                if(n-1-deg[i]<=1)break;
                if(mp[i][j]==0){
                    if(lst!=0){
                        invert(vector<int>{i,j,lst});
                        //cout<<i<<" "<<j<<" "<<lst<<endl;
                        mp[i][j]=mp[j][i]=1;
                        mp[i][lst]=mp[lst][i]=1;
                        deg[i]+=2;
                        if(!mp[lst][j])deg[j]+=2,deg[lst]+=2;
                        mp[lst][j]^=1,mp[j][lst]^=1;
                        lst=0;
                    }else{
                        lst=j;
                    }
                }
            }
        }
    }else{
        int ans=0;
        for(int i=1;i<=n;i++){
            ans+=(n-1);
            if((k-1)%2==0){
                if((n-1-deg[i])%2==1){
                    ans--;
                }
            }
            // if(m==76||m==69){
            //     cout<<deg[i]<<endl;
            // }
        }
        ans/=2;
        int ww=k*(k-1)/2;
        if((ans-m)%2==1&&ww%2==0){
            ans--;
            // if(k%2==1){
            //     ans-=2;
            // }
        }
        //cout<<ans<<endl;
        report(ans);
    }
}