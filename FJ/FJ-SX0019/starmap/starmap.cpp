#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int cid;
void init(int c, int t) {
    cid=c;
    return;
}
const int N=510;
int n,m,k,p;
bool o[N][N];
namespace sp1{
    int d[N];
    void work(){
        for(int i=1;i<=n;i++)
            d[i]=0;
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                d[i]+=o[i][j];
        int ans=n*(n-1)/2;
        if(k&1){
            int cnt=0;
            for(int i=1;i<=n;i++)
                cnt+=(d[i]&1)!=((n-1)&1);
            cnt/=2;
            ans-=cnt;
            if(k*(k-1)%4==0)
                if((ans&1)!=(m&1))
                    ans--;
        }
        else
            if(k*(k-1)%4==0)
                if((ans&1)!=(m&1))
                    ans--;
        report(ans);
    }
}
namespace sp2{
    bitset <1<<14> bs[1<<14];
    int t,id[N][N];
    vector <int> b;
    int w[1<<8];
    int ans;
    void work(){
        memset(bs,0,sizeof(bs));
        t=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                id[i][j]=t++;
        b.clear();
        for(int s=0;s<(1<<n);s++){
            if(__builtin_popcount(s)!=k)
                continue;
            vector <int> vec;
            for(int i=1;i<=n;i++)
                if((s&(1<<(i-1))))
                    vec.push_back(i);
            int x=vec[0],y=vec[1],z=vec[2];
            w[s]=(1<<id[x][y])|(1<<id[x][z])|(1<<id[y][z]);
            b.push_back(s);
        }
        ans=0;
        int st=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(o[i][j])
                    st|=1<<id[i][j];
        queue <int> qe;
        qe.push(st);
        map <int,int> frm;
        while(qe.empty()==0){
            int s=qe.front();
            if(__builtin_popcount(s)>__builtin_popcount(ans))
                ans=s;
            qe.pop();
            for(int x:b){
                int t=s^w[x];
                if(bs[t>>14][t&((1<<14)-1)])
                    continue;
                bs[t>>14][t&((1<<14)-1)]=1;
                qe.push(t);
                frm[t]=x;
            }
        }
        report(__builtin_popcount(ans));
        vector <vector<int>> res;
        int x=ans;
        while(x!=st){
            int s=frm[x];
            vector <int> vec;
            for(int i=1;i<=n;i++)
                if((s&(1<<(i-1))))
                    vec.push_back(i);
            res.push_back(vec);
            x^=w[s];
        }
        reverse(res.begin(),res.end());
        while((int)res.size()>p)
            res.pop_back();
        for(auto it:res)
            invert(it);
    }
}
void starmap(int nn,int mm,int kk,int pp,vector<int> u,vector<int> v){
    n=nn,m=mm,k=kk,p=pp;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            o[i][j]=0;
    for(int i=0;i<m;i++)
        o[u[i]][v[i]]=o[v[i]][u[i]]=1;
    if(cid==1||cid==2){
        sp2::work();
        return ;
    }
    sp1::work();
}
