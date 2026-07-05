#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int Mytot=0;
int Mybit[250005];
int Myid[505][505];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    Mytot=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++) Myid[i][j]=++Mytot,Mybit[Mytot]=0;
    }
    for(int i=0;i<m;i++){
        if(u[i]>v[i]) swap(u[i],v[i]);
        Mybit[Myid[u[i]][v[i]]]=1;
    }
    vector<int> pm(n+1,0);
    for(int i=1;i<=n;i++) pm[i]=i;
    mt19937 rnd(218142);
    shuffle(pm.begin()+1,pm.end(),rnd);
    // for(int i=1;i<=n;i++) cerr<<pm[i]<<"\n";
    if(k==3){
        int now=m;
        vector<vector<int>> opt;
        for(int t=0;;t++){
            int fl=0;
            int i=0,j=0,k=0,b1=0,b2=0,b3=0,sum=0;
            for(int I=1;I<=n;I++) for(int J=I+1;J<=n;J++) for(int K=J+1;K<=n;K++){
                i=pm[I],j=pm[J],k=pm[K];
                if(i>j) swap(i,j);
                if(j>k) swap(j,k);
                if(i>j) swap(i,j);
                b1=Myid[i][j],b2=Myid[j][k],b3=Myid[i][k];
                sum=Mybit[b1]+Mybit[b2]+Mybit[b3];
                // if(i==5) cerr<<i<<" "<<j<<" "<<k<<"\n";
                if(sum<=1){
                    now+=3-2*sum;
                    vector<int> tmp(3,0);
                    tmp[0]=i,tmp[1]=j,tmp[2]=k;
                    opt.push_back(tmp);
                    Mybit[b1]^=1,Mybit[b2]^=1,Mybit[b3]^=1;
                    fl=1;
                }
            }
            if(!fl){
                // cerr<<t<<"\n";
                break;
            }
        }
        
        report(now);
        for(auto vec:opt) invert(vec);
        return;
    }else{
        vector<vector<int>> allopt;
        vector<int> tmp(k,0);
        for(int s=0;s<(1<<n);s++){
            int cnt=0;
            for(int i=1;i<=n;i++){
                if(s&(1<<(i-1))) cnt++;
            }
            if(cnt==k){
                cnt=0;
                for(int i=1;i<=n;i++){
                    if(s&(1<<(i-1))) tmp[cnt++]=i;
                }
                allopt.push_back(tmp);
            }
        }
        shuffle(allopt.begin(),allopt.end(),rnd);
        vector<vector<int>> opt;
        int now=m;
        for(int t=0;;t++){
            int fl=0;
            int sum=0;
            for(auto x:allopt){
                sum=0;
                for(int i:x) for(int j:x){
                    if(i<j) sum+=Mybit[Myid[i][j]];
                }
                if(k*(k-1)/2-2*sum>0){
                    opt.push_back(x);
                    fl=1;
                    // for(int i:x) cerr<<i<<" ";
                    // cerr<<"\n";
                    now+=k*(k-1)/2-2*sum;
                    for(int i:x) for(int j:x){
                        if(i<j) Mybit[Myid[i][j]]^=1;
                    }
                }
            }
            if(!fl) break;
        }
        report(now);
        for(auto vec:opt) invert(vec);
    }
}
