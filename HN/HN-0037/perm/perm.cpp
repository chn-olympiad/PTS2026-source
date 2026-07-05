#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
    return ;
}
const int maxn = 1e5+114;
vector<int> perm(int n){
    vector< pair<int,int> > pre,suf;//前缀 min 与后缀 min
    int lst=1e9;
    bool f0=false;
    for(int i=0;i+1<n;i++){
        //询问 [0,i] 的 min
        //也就是 [i+1,n-1] 的 mex
        int c=query(i+1,n-1);
        if(c<lst){
            pre.push_back({i,c});
            lst=c;
            if(c==0){
                f0=true;
                break;
            }
        }
    }
    //如果没有询问到 0
    if(f0==false) pre.push_back({n-1,0});
    int pos0=pre.back().first;
    lst=1e9;
    for(int i=n-1;i>pos0;i--){
        //询问 [i,n-1] 的 min
        //也就是 [0,i-1] 的 mex
        int c=query(0,i-1);
        if(c<lst){
            suf.push_back({i,c});
            lst=c;
        }
    }
    suf.push_back({pos0,0});
    //对于剩下的位置计算限制，按照限制排序后跟排序后剩下的数匹配
    vector< pair<int,int> > P;//(限制，位置)
    reverse(pre.begin(),pre.end());
    for(int i=0;i+1<pre.size();i++){
        for(int j=pre[i].first-1;j>pre[i+1].first;j--) P.push_back({pre[i+1].second,j});
    }
    reverse(suf.begin(),suf.end());
    for(int i=0;i+1<suf.size();i++){
        for(int j=suf[i].first+1;j<suf[i+1].first;j++) P.push_back({suf[i+1].second,j});
    }
    sort(P.begin(),P.end());
    vector<int> cnt(n),res(n);
    for(int i=0;i<n;i++) cnt[i]=1;
    for(pair<int,int> now:pre) cnt[now.second]=0,res[now.first]=now.second;
    for(pair<int,int> now:suf) cnt[now.second]=0,res[now.first]=now.second;
    vector<int> vec;
    for(int i=0;i<n;i++){
        if(cnt[i]==1) vec.push_back(i);
    }
    sort(vec.begin(),vec.end());
    for(int i=0;i<vec.size();i++){
        res[P[i].second]=vec[i];
    }
    return res;
}