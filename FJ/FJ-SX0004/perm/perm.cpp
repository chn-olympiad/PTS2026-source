#include "perm.h"
#include<bits/stdc++.h>
#define pb emplace_back
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define ll long long
using namespace std;
int cc;
void init(int c, int t) {
    cc=c;
    return;
}
typedef pair<int,int> pii;
queue<int> s,ups;
vector<int> ans;
const int N=3e4+10;
int pre[N],suf[N];
void ins(int l,int r)
{
    for(int i=l;i<=r;i++) ups.push(i);
}
void upd()
{
    while(sz(ups))
    {
        ans[s.front()]=ups.front();
        s.pop();
        ups.pop();
    }
}
vector<int> perm(int n) {
    ans.resize(n);
    while(sz(s)) s.pop();
    while(sz(ups)) ups.pop();
    int p0=0;
    for(int i=n-1;i>=0;i--)
    {
        pre[i]=query(0,i);
        if(!pre[i])
        {
            p0=i+1;
            break;
        }
    }
    suf[0]=pre[n-1];
    for(int i=1;i<=p0;i++) suf[i]=query(i,n-1);
    ans[p0]=0;
    int l,r;
    l=r=p0;
    if(pre[p0]==1) 
    {
        r++;
        while(pre[r]==1) s.push(r),r++;
        ans[r]=1;
    }
    else{
        l--;
        while(suf[l]==1) s.push(l),l--;
        ans[l]=1;
    }
    int lst=min(pre[r],suf[l]);
    ins(2,lst-1);
    while(l!=0||r!=n-1)
    {
        int pos;
        if(pre[r]==lst) 
        {
            r++;
            while(pre[r]==lst) s.push(r),r++;
            pos=r;
        }
        else{
            l--;
            while(suf[l]==lst) s.push(l),l--;
            pos=l;
        }
        ans[pos]=lst;
        int nw=min(pre[r],suf[l]);
        ins(lst+1,nw-1);
        lst=nw;
    }
    upd();
    return ans;
}  
