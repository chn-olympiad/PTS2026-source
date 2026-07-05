#include<bits/stdc++.h>
#include"starmap.h"
#define vc vector
#define fr(i,l,r) for(int i=l;i<=r;i++)
#define gr(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=510,M=1e6+10;
int mp[N][N],C,cnt;
vc<int>ans[M],p;
void init(int c,int t){C=c;}
void wrk(int x,int y,int z){
    ans[++cnt].push_back(x);
    ans[cnt].push_back(y);
    ans[cnt].push_back(z);
    mp[x][y]^=1,mp[y][x]^=1,mp[y][z]^=1;
    mp[z][y]^=1,mp[x][z]^=1,mp[z][x]^=1;
}
void starmap(int n,int m,int k,int P,vc<int>u,vc<int>v){
    fr(i,0,m-1)
        mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    fr(i,1,n) fr(j,1,n)
        if(i!=j) mp[i][j]^=1;
    if(k==2){
        report(n*(n-1)/2);
        fr(i,1,n) fr(j,1,n){
            if(!mp[i][j]) continue;
            mp[i][j]=mp[j][i]=0;
            p.clear();
            p.push_back(i),p.push_back(j);
            invert(p);
        }
        return;
    }
    fr(i,1,n){
        p.clear();
        fr(j,1,n) if(mp[i][j])
            p.push_back(j);
        for(int j=0;j+1<p.size();j+=2)
            wrk(i,p[j],p[j+1]);
    }
    int as=0;
    fr(i,1,n) fr(j,1,n) as+=mp[i][j];
    as=n*(n-1)/2-as/2,report(as);
    if(k==3){
        fr(i,1,cnt) invert(ans[i]),ans[i].clear();
    }
    else{
        fr(i,1,cnt){
            p.clear();
            fr(j,1,n){
                if(p.size()==k-2) break;
                if(j==ans[i][0]) continue;
                if(j==ans[i][1]) continue;
                if(j==ans[i][2]) continue;
                p.push_back(j);
            }
            p.push_back(ans[i][0]),p.push_back(ans[i][1]);
            invert(p),p.pop_back(),p.pop_back();
            p.push_back(ans[i][0]),p.push_back(ans[i][2]);
            invert(p),p.pop_back(),p.pop_back();
            p.push_back(ans[i][1]),p.push_back(ans[i][2]);
            invert(p),p.pop_back(),p.pop_back();
            ans[i].clear();
        }
    }
    cnt=0;fr(i,1,n) fr(j,1,n) mp[i][j]=0;
}
//绝望了，我咋啥都不会