#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int d[100100],used[100100];
bool p[1010][1010];
void init(int c, int t) {
    return;
}
void push(int x,int y,int z){
    vector<int>v;v.push_back(x),v.push_back(y),v.push_back(z);
    // cerr<<x<<"!!!"<<y<<" "<<z<<"\n";
    invert(v);
    for (int i=0;i<3;i++)
    for (int j=0;j<3;j++)
    if(i!=j)p[v[i]][v[j]]^=1;
}
int np,kp,ans;
bitset<(1<<28)+10>uk;
vector<int>now,as;
void dfs(int x,int dep,int pre){
    // if(dep>2)return ;
    // if(np==8&&kp==4&&dep>5)return;
    // if(kp==6&&dep>5)return;
    int zong=0;
    int sum=0;
    for (int i=1;i<=np;i++)
    for (int j=i+1;j<=np;j++)
    if(p[i][j])zong++,sum=sum<<1|1;
    else sum=sum<<1;
    if(zong<=ans){ans=zong;as=now;}
    
    // if(uk[sum])return ;uk[sum]=1;
    int nn=(1<<np);
    for (int i=x;i<nn;i++)
    if(__builtin_popcount(i)==kp){
        for (int ii=1;ii<=np;ii++)
        if(i>>(ii-1)&1)
        for (int jj=1;jj<=np;jj++)
        if(ii!=jj)
        if(i>>(jj-1)&1)p[ii][jj]^=1;
        now.push_back(i);
        dfs(x+1,dep+1,zong);
        now.pop_back();
        for (int ii=1;ii<=np;ii++)
        if(i>>(ii-1)&1)
        for (int jj=1;jj<=np;jj++)
        if(ii!=jj)
        if(i>>(jj-1)&1)p[ii][jj]^=1;
    }
}
void starmap(int n, int m, int k, int pp, vector<int> uu,
    vector<int> vv) {np=n,kp=k;
    for (int i=1;i<=n;i++)
    d[i]=0,used[i]=0;
    for (int i=1;i<=n;i++)
    for (int j=1;j<=n;j++)p[i][j]=1;
    for (int i=0;i<m;i++)
    d[uu[i]]^=1,d[vv[i]]^=1,p[uu[i]][vv[i]]=p[vv[i]][uu[i]]=0;
    int ct=0;
    if(k==2){
        report(n*(n-1)/2);
        for (int i=1;i<=n;i++)
        for (int j=i+1;j<=n;j++)
        if(p[i][j]){
            vector<int>v;
            v.push_back(i),v.push_back(j);
            invert(v);
        }
        return ;
    }
    // if(k!=3&&n<=8)
    {
        uk.reset();
        ans=n*(n-1)/2+1;
        as.clear();
        dfs(0,0,ans);
        cerr<<"$$$\n";
        // cout<<ans<<"\n";
        report(n*(n-1)/2-ans);
        for (auto i:as){
            vector<int>v;
            for (int ii=1;ii<=np;ii++)
            if(i>>(ii-1)&1)v.push_back(ii);
            // assert(v.size()==kp&&np==n);
            // for (auto i:v)cerr<<i<<" ";cerr<<"\n";
            invert(v);
        }
        return ;
    }
    for (int i=1;i<=n;i++)
    if(d[i]==n%2)ct++;
    // cerr<<n<<" "<<k<<" "<<ct<<"!!!\n";
    // cerr<<n<<" "<<k<<" "<<n*(n-1)/2-ct/2<<"\n";
    if(k==3){
        // cerr<<"$$$\n";
        report(n*(n-1)/2-ct/2);
        vector<int>v;
        for (int i=1;i<=n;i++)
        if(d[i]==n%2)v.push_back(i);//,cerr<<i<<"!!!\n";
        for (int i=0;i<v.size();i+=2){
            used[v[i]]=used[v[i+1]]=1;
            // cerr<<v[i]<<" "<<v[i+1]<<"\n";
            int pre=0;
            for (int j=n;j>=1;j--)
            if(!used[j]){
                if(p[v[i]][j]){
                    if(pre)push(v[i],j,pre),pre=0;
                    else pre=j;
                }else if(!p[v[i]][j]){
                    if(pre)push(v[i],j,pre),pre=j;
                }
            }
            pre=0;
            for (int j=n;j>=1;j--)
            if(!used[j]){
                if(p[v[i+1]][j]){
                    if(pre)push(v[i+1],j,pre),pre=0;
                    else pre=j;
                }else if(!p[v[i+1]][j]){
                    if(pre)push(v[i+1],j,pre),pre=j;
                }
            }
            if(pre)push(v[i],v[i+1],pre);
        }
        for (int i=1;i<=n;i++)
        if(!used[i]){
            used[i]=1;
            int pre=0;
            for (int j=n;j>=1;j--)
            if(!used[j]){
                if(p[i][j]){
                    if(pre)push(i,j,pre),pre=0;
                    else pre=j;
                }else if(!p[i][j]){
                    if(pre)push(i,j,pre),pre=j;
                }
            }
        }
        return ;

    }
}
