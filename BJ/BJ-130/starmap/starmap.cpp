#include "starmap.h"
#include<iostream>
#include<cstring>
using namespace std;
const int N=505;
int a[N][N];
int C;

void init(int c,int t) {
    C=c;
    return;
}

int popCount(int num){
    int cnt=0;
    while(num){
        cnt++;
        num-=num&-num;
    }
    return cnt;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    vector<int> ans;
    memset(a,0,sizeof(a));
    for(int i=0;i<m;i++){
        a[u[i]][v[i]]=1;
    }
    while(p--){
        int maxx=-1,maxid=-1;
        for(int i=0;i<1<<n;i++){
            if(popCount(i)!=k)continue;
            int cnt0=0;
            vector<int> choosed;
            for(int j=1;j<=n;j++){
                if(i&1<<j-1){
                    choosed.push_back(j);
                    // cout<<j<<",";
                }
            }
            for(int x:choosed){
                for(int y:choosed){
                    if(x>=y)continue;
                    cnt0+=a[x][y]==0;
                    cnt0-=a[x][y]==1;
                }
            }
            if(cnt0>0){
                if(cnt0>maxx){
                    maxx=cnt0;
                    maxid=i;
                    // cout<<"OK"<<cnt0<<","<<maxid<<endl;
                }
            }
        }
        if(maxx==-1)break;
        // cout<<"*"<<maxid<<endl;
        ans.push_back(maxid);
        vector<int> choosed;
        for(int j=1;j<=n;j++){
            if(maxid&1<<j-1){
                choosed.push_back(j);
            }
        }
        for(int x:choosed){
            for(int y:choosed){
                if(x>=y)continue;
                a[x][y]^=1;
            }
        }
    }
    int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            cnt+=a[i][j]==1;
        }
    }
    report(cnt);
    for(int i:ans){
        vector<int> tmp;
        for(int j=1;j<=n;j++){
            if(i&1<<j-1)tmp.push_back(j);
        }
        invert(tmp);
    }
}
