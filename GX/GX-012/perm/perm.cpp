#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=3e5+10;
int p[15][15];
void init(int c,int t){
    return;
}
int get_mex(vector<int>v,int l,int r){
    set<int>s;
    for(int i=l;i<=r;i++)
        s.insert(v[i]);
    int m=0;
    for(auto i:s)
        if(m==i)
            m++;
        else break;
    return m;
}
vector<int>permA(int n){
    int q[maxn];
    bool vis[maxn];
    memset(vis,false,sizeof(vis));
    q[0]=1,vis[0]=true;
    vector<int>vec(n,0);
    for(int i=1;i<n;i++)
        q[i]=query(0,i);
    int pre=1;
    for(int i=0;i<n;i++){
        if(q[i]!=pre)
            vis[pre]=true,vec[i]=pre;
        pre=q[i];
    }
    int id=0;
    for(int i=1;i<n;i++){
        while(vis[id])
            id++;
        if(!vec[i])
            vec[i]=id,vis[id]=true;
    }
    return vec;
}
vector<int>perm(int n){
    vector<int>vec(n);
    memset(p,0,sizeof(p));
    for(int i=0;i<n;i++)
        vec[i]=i;
    for(int len=1;len<=n;len++)
        for(int i=0;i+len-1<n;i++){
            int j=i+len-1;
            p[i][j]=query(i,j);
        }
    do{
        bool flag=true;
        for(int l=0;l<n;l++){
            for(int r=l;r<n;r++)
                if(get_mex(vec,l,r)!=p[l][r]){
                    flag=false;
                    break;
                }
            if(!flag)
                break;
        }
        if(flag)
            break;
    }while(next_permutation(vec.begin(),vec.end()));
    return vec;
}
//15pts
