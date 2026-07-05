#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
struct node{
    int l,r,x;
};
int N;
void init(int c, int t) {
    return;
}
map<pair<int,int>,int>mp;
int query1(int l,int r)
{
    if(l==0&&r==N-1)return N;
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
std::vector<int> perm(int n) {
    mp.clear();
    N=n;
    vector<int>ans(n,0);
    vector<int>tag(n+1,0);
    vector<node>req;
    //find 0
    int l=0,r=n-1;
    while(l<r)
    {
        int mid=l+r>>1;
        if(query1(l,mid)==0)l=mid+1;
        else r=mid;
    }
    tag[0]=1;
    ans[l]=0;
    int L=l,R=l,x=1,lasl=l,lasr=l;
    for(int i=1;i<=n-1;i++)
    {
        if(x>i)continue;
        if(query1(0,R)>i)
        {
            L--;
            while(query1(L,R)==i&&L>0)L--;
            ans[L]=i;
            tag[i]=1;
            x=query1(L,R);
            req.push_back({L,R,x-1});
        }
        else
        {
            R++;
            while(query1(L,R)==i&&R<n-1)R++;
            ans[R]=i;
            tag[i]=1;
            x=query1(L,R);
            req.push_back({L,R,x-1});
        }
    }
    int cur=2;
    for(auto t:req)
    {
        int l=t.l,r=t.r,x=t.x;
        for(int i=l+1;i<lasl;i++)
        {
            while(tag[cur]&&cur<=n-1)cur++;
            ans[i]=cur;
            tag[cur]=1;
        }
        for(int i=lasr+1;i<r;i++)
        {
            while(tag[cur]&&cur<=n-1)cur++;
            ans[i]=cur;
            tag[cur]=1;
        }
        lasl=l,lasr=r;
    }
    return ans;
}
