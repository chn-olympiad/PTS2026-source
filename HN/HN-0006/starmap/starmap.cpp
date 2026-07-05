#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int M=505;
int _,T,ans,cnt;
int e[M][M],a[M][M];
int n,m,k,p;
mt19937 rd(random_device{}());
vector<vector<int> >vec,tmp;
void init(int c,int t){
    _=c,T=t;
}
int check(){
    int cnt=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            cnt+=a[i][j];
    return cnt/2;
}
vector<int>mk(){
    set<int>st;
    st.clear();
    while(st.size()<k){
        st.insert(rd()%n+1);
    }
    vector<int>v={};
    for(int x:st)v.emplace_back(x);
    return v;
}
void change(vector<int>vec){
    for(int i=vec.size()-1;i>=0;i--){
        for(int j=i-1;j>=0;j--){
            a[vec[i]][vec[j]]^=1;
            a[vec[j]][vec[i]]^=1;
            if(a[vec[i]][vec[j]])cnt+=2;
            else cnt-=2;
        }
    }
}
void starmap(int _n, int _m, int _k, int _p, vector<int> u,vector<int> v){
    n=_n,m=_m,k=_k,p=_p;ans=0;cnt=0;
    memset(e,0,sizeof(e));
    for(int i=0;i<m;i++)e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            a[i][j]=e[i][j];
            cnt+=a[i][j];
        }
    }
    ans=max(ans,cnt/2);
    for(int i=1;i<=50000;i++){
        tmp.clear();cnt=0;
        for(int j=1;j<=n;j++){
            for(int k=1;k<=n;k++){
                a[j][k]=e[j][k];
                cnt+=a[j][k];
            }
        }
        for(int j=1;j<=p;j++){
            auto sum=mk();
            tmp.emplace_back(sum);
            change(sum);
            // int val=check();
            // assert(cnt%2==0);
            if(cnt/2>ans)ans=cnt/2,vec=tmp;
        }
    }
    // cout<<vec.size()<<"\n";
    // cout<<ans<<" ";
    // for(auto x:vec){
    //     for(auto y:x){
    //         cout<<y<<" ";
    //     }
    //     cout<<"\n";
    // }
    report(ans);
    for(auto x:vec)invert(x);
    return;
}