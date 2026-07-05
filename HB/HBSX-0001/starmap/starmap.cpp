#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

namespace Solve{
    int n,m,k,p;
    vector<int> u,v;
    int deg[510],line[510][510];
    void getans(){
        int cntk=k*(k-1)/2,cntn=n*(n-1)/2;
        for(int i=1;i<=n;++i) deg[i]=0;
        for(auto x:u) ++deg[x];
        for(auto x:v) ++deg[x];
        if(k&1){
            int cnt=0;
            for(int i=1;i<=n;++i){
                if(((n-1)&1)!=(deg[i]&1)) ++cnt;
            }
            cntn-=cnt/2;
        }
        if((cntk&1)==0&&(m&1)!=(cntn&1)) --cntn;
        vector<int> sum(4);
        for(int i=1;i<=n;++i) ++sum[deg[i]%4];
        if(k%4==1&&cntn>=n*(n-1)/2-1){
            int tag=1;
            if(sum[(n-1)&1]+sum[((n-1)&1)+2]!=n) tag=0;
            if((sum[(n-1)%4]&1)==(n&1)) tag=0;
            if(tag) cntn-=2;
        }
        report(cntn);
    }
    void Rev(int i,int j){
        if(line[i][j]){
            --deg[i],--deg[j];
            line[i][j]^=1,line[j][i]^=1;
        }
        else{
            ++deg[i],++deg[j];
            line[i][j]^=1,line[j][i]^=1;
        }
    }
    void Solve(){
        vector<int> T;
        if(k==3){
            for(int i=1;i<=n;++i) deg[i]=0;
            for(int i=0;i<m;++i) ++deg[u[i]],++deg[v[i]];
            while(1){
                int Tag=0;
                for(int i=1;i<=n;++i){
                    if(n-1-deg[i]>=2){
                        Tag=1;
                        vector<int> s;
                        int tot=1;s.push_back(i);
                        for(int j=1;j<=n;++j){
                            if(i==j) continue;
                            if(!line[i][j]) ++tot,s.push_back(j);
                            if(tot>=3) break;
                        }
                        Rev(s[0],s[1]);
                        Rev(s[1],s[2]);
                        Rev(s[0],s[2]);
                        invert(s);
                        break;
                    }
                }
                if(!Tag) break;
            }
        }
    }
    void solve(){
        getans();
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j){
                line[i][j]=0;
            }
        }
        for(int i=0;i<m;++i){
            line[u[i]][v[i]]=1;
            line[v[i]][u[i]]=1;
        }
        Solve();
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    Solve::n=n,Solve::m=m,Solve::k=k,Solve::p=p;
    Solve::u=u,Solve::v=v;
    Solve::solve();
    return;
}