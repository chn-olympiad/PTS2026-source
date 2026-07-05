#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

/*
//test
#define ll cout<<"----"<<endl
void report(int x){
    cout<<x<<endl;
}
//*/

void init(int c, int t){};
inline int f(int n){
    return n*(n-1)/2;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
    int val=f(k);

    vector<int>d;
    d.resize(n+1,n-1);
    for(int i=0;i<m;i++){
        d[u[i]]--; d[v[i]]--;
    }
    vector<int>cnt;
    cnt.resize(n,0);
    for(int i=1;i<=n;i++){
        cnt[d[i]]++;
    }
    int sum=0;
    for(int i=1;i<n;i++){
        sum+=(i/(k-1))*cnt[i];
    }
    cout<<sum<<endl;

    sum/=k;
    sum=min(sum,p);
    sum*=val;

    sum+=m;
    report(sum);
};

/*
//test
int main(){

    int n,m,k,p;
    vector<int>u,v;
    //cin>>n>>m>>k>>p;
    n=6,m=1,k=3,p=20;
    u.push_back(1);
    v.push_back(2);

    /*
    for(int i=0;i<m;i++){
        int t1,t2;
        cin>>t1>>t2;
        u.push_back(t1);
        v.push_back(t2);
    }
    starmap(n,m,k,p,u,v);
}
//*/
