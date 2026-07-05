#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
/*
先二分出0的位置，每次加入一个数字时左右一个方向查询一次确定位置，再枚举确定。
其它数随便填都行。
需要约 2n+logn 次操作。
有62.5分左右
考虑倒着做，把加数改成删数。
把位置确定的数称为关键点，整个序列左右的数一定是关键点，并且1次询问可确定。
从大的那一边缩小区间，直到找到新的关键点。
操作次数 n+eps ?
哦
除了前两次询问长度为 n-1 ,每次操作的区间长度会恰好减少1
所以需要n次询问。
最后按照加数的方式把所有数字填进去即可。
*/
void init(int c, int t) {
    return;
}
vector<int>ans;
set<int>s;
int ok[1000010];
map<int,int>mp[30010];
std::vector<int> perm(int n) {
    s.clear();
    for(int x=0;x<=n;x++)mp[x].clear();
    ans.clear();
    for(int x=1;x<=n;x++)ans.push_back(0);
    for(int x=0;x<n;x++)ok[x]=0;
    int l=0,r=n-1;
    int val1=query(0,r-1),val2=query(1,r);
    mp[0][r-1]=val1;mp[1][r]=val2;
    mp[0][r]=n;
    ans[r]=val1;
    ans[l]=val2;
    swap(val1,val2);
    //val1:左边的值
    //val2:右边的值
    int len=n-2;
    ok[val2]=r+1,ok[val1]=l+1;
    while(len>0){
        if(val1>val2){
            int val=query(l+2,r);
            mp[l+2][r]=val;
            if(val<val1){
                ans[l+1]=val;
                ok[val]=l+2;
                val1=val;
            }
            l++;
        }
        else{
            int val=query(l,r-2);
            mp[l][r-2]=val;
            if(val<val2){
                ans[r-1]=val;
                ok[val]=r;
                val2=val;
            }
            r--;
        }
        len--;
    }
    l=ok[0],r=ok[0];
    int lst=1,lq=0;
    for(int x=1;x<n;x++){
        if(ok[x]!=0){
            if(ok[x]<l){
                for(int y=ok[x]+1;y<l;y++)s.insert(y);
                l=ok[x];
            }
            else{
                for(int y=r+1;y<ok[x];y++)s.insert(y);
                r=ok[x];
            }
            int nw=mp[l-1][r-1];
            if(nw==0){
                if(l>1&&mp[l-2][r-1]!=0){
                    nw=mp[l-2][r-1];
                    if(ans[l-2]<nw)nw=ans[l-2];
                }
                else if(r<n&&mp[l-1][r]!=0){
                    nw=mp[l-1][r];
                    if(ans[r]<nw)nw=ans[r];
                }
            }
            //cerr<<l<<' '<<r<<' '<<lst<<' '<<nw<<' '<<lq<<' '<<x<<'\n';
            for(int y=lst+1;y<nw;y++){
                int wz=*s.begin();
                ans[wz-1]=y;
                s.erase(wz);
            }
            lst=nw;
            lq=x;
        }
    }
    for(int y=lst+1;y<n;y++){
        int wz=*s.begin();
        ans[wz-1]=y;
        s.erase(wz);
    }
    return ans;
    /*
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        int val=query(l,mid);
        if(val>0)r=mid;
        else l=mid+1;
    }
    int lst=1;
    while(lst<n){
        int op;
        if(l==0)op=1;
        else if(r==n-1)op=0;
        else{
            int val=query(l,n-1);
            if(val>lst)op=1;
            else op=0;
        }
        while(1){
            if(op==1){
                r++;
                s.insert(r);
            }
            else{
                l--;
                s.insert(l);
            }
            int val=query(l,r);
            if(val>lst){
                if(op==1){
                    ans[r]=lst;
                    s.erase(r);
                }
                else{
                    ans[l]=lst;
                    s.erase(l);
                }
                for(int x=lst+1;x<val;x++){
                    int v=*s.begin();
                    ans[v]=x;
                    s.erase(v);
                }
                lst=val;
                break;
            }
        }
    }
    return ans;*/
}