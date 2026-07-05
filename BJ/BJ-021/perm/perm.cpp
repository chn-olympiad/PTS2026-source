#include<bits/stdc++.h>
#include"perm.h"
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
void init(int c, int t){}
std::vector<int> perm(int n){
    auto qu=[&](int l,int r){
        if(l==0&&r==n-1)return n;
        return query(l,r);
    };
    vector<int>pre(n),suf(n);
    int id=0;
    down(i,n-1,0){
        pre[i]=qu(0,i);
        if(!pre[i]){id=i+1;break;}
    }
    int l=id,r=id;
    suf[l]=qu(l,n-1);
    vector<int>ans(n);
    set<int>s;
    up(i,0,n-1)s.insert(i);
    ans[l]=0;s.erase(l);
    while(1){
        if(l==0&&r==n-1)break;
        int v=0;
        if(suf[l]>pre[r]){
            v=pre[r++];while(1){if(pre[r]!=v)break;r++;}
            ans[r]=v;s.erase(r);
        }else{
            v=suf[l--];while(1){
                suf[l]=qu(l,n-1);
                if(suf[l]!=v)break;l--;
            }ans[l]=v;s.erase(l);
        }
        int nw=min(suf[l],pre[r]);
        up(i,v+1,nw-1){
            auto it=s.lower_bound(l);
            ans[*it]=i;s.erase(it);
        }
    }
    return ans;
}