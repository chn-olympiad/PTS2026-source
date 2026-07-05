#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){}
const int N=3e4+5;
int n;
int get_query(int l,int r){
    if(l==1&&r==n)return n;
    return query(l-1,r-1);
}
typedef pair<int,int>pii;
#define fi first
#define se second
int ans[N];
int pre[N],suf[N];
bool fl[N];
int cur;
int get_nxt(){
    while(fl[cur])cur++;
    fl[cur]=1;
    return cur;
}
vector<int>perm(int n){
    ::n=n;
    memset(pre,0,sizeof(pre));
    memset(suf,0,sizeof(suf));
    memset(fl,0,sizeof(fl));
    memset(ans,-1,sizeof(ans));
    int pos=n;
    for(int i=1;i<=n;i++){
        suf[i]=get_query(i,n);
        if(!suf[i]){
            pos=i-1;
            break;
        }
    }
    for(int i=pos;i<=n;i++)pre[i]=get_query(1,i);
    vector<pii>vl,vr;
    fl[0]=1;
    ans[pos]=0;
    for(int i=pos+1;i<=n;i++)if(pre[i]!=pre[i-1]){
        fl[pre[i-1]]=1;
        ans[i]=pre[i-1];
        vl.push_back({ans[i],i});
    }
    for(int i=pos-1;i>=1;i--)if(suf[i]!=suf[i+1]){
        fl[suf[i+1]]=1;
        ans[i]=suf[i+1];
        vr.push_back({ans[i],i});
    }
    cur=0;
    int l=pos,r=pos;
    auto it1=vl.begin(),it2=vr.begin();
    while(it1!=vl.end()&&it2!=vr.end()){
        if(it1->fi<it2->fi){
            r++;
            while(r<it1->se){
                ans[r]=get_nxt();
                r++;
            }
            it1++;
        }else{
            l--;
            while(l>it2->se){
                ans[l]=get_nxt();
                l--;
            }
            it2++;
        }
    }
    while(it1!=vl.end()){
        r++;
        while(r<it1->se){
            ans[r]=get_nxt();
            r++;
        }
        it1++;
    }
    while(it2!=vr.end()){
        l--;
        while(l>it2->se){
            ans[l]=get_nxt();
            l--;
        }
        it2++;
    }
    vector<int>res(n);
    for(int i=1;i<=n;i++)res[i-1]=ans[i];
    return res;
}