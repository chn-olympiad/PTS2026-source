#include <bits/stdc++.h>
#include "perm.h"
int C,T;
const int N=30005;
void init(int c,int t){
    C=c,T=t;
    return;
}
int find(int n)
{
    int l=0,r=n-1;
    while(l<r)
    {
        int mid=(l+r)>>1;
        if(query(0,mid)) r=mid;
        else l=mid+1;
    }
    return l;
}
int q[15][15];
bool check(std::vector<int> x,int pos)
{
    for(int l=0;l<=pos;++l)
    {
        for(int r=pos;r<10;++r)
        {
            int nw=0;
            for(int i=l;i<=r;++i) nw|=(1<<x[i]);
            if((nw & (-nw))!=q[l][r]) return 0;
        }
    }
    return 1;
}
std::vector<int> perm(int n)
{
    std::vector<int> ret;    
    ret.resize(n);
    if(1<=C && C<=3)
    {
        int pos=find(n);
        memset(q,0,sizeof(q));
        for(int l=0;l<n;++l) for(int r=l;r<n;++r) q[l][r]=query(l,r);
        ret=std::vector<int>{0,1,2,3,4,5,6,7,8,9};
        do{
            if(ret[pos]) continue;
            if(check(ret,pos)) break;
        }while(next_permutation(ret.begin(),ret.end()));
    }
    else if(9<=C && C<=10)
    {
        ret[0]=0;
        bool vis[N];
        std::vector<int> tmp,aa;
        tmp.resize(n);
        for(int i=1;i<n;++i) tmp[i]=query(0,i),vis[i]=0;
        for(int i=2;i<n;++i) if(tmp[i]!=tmp[i-1]) ret[i]=tmp[i-1],vis[ret[i]]=1;
        for(int i=1;i<n;++i) if(!vis[i]) aa.push_back(i);
        int it=0;
        for(int i=1;i<n;++i) if(!ret[i]) ret[i]=aa[it++];
    }
    else if(11<=C && C<=12)
    {
        int l=find(n),r=l,pos=l;
        if(l==0) for(int i=0;i<n;++i) ret[i]=i;
        else if(l==n-1) for(int i=0;i<n;++i) ret[i]=n-i-1;
        else
        {
            r=l;
            int k=1;
            while(l && r<n-1)
            {
                if(query(l-1,pos)>k) ret[l-1]=k,l--,k++;
                else ret[r+1]=k,r++,k++;
            }
            if(l) for(int i=l-1;~i;--i) ret[i]=(k++);
            else if(r<n-1) for(int i=r+1;i<n;++i) ret[i]=(k++);
        }
    }

    return ret;
}
