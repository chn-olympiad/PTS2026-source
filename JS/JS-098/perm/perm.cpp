#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4+10;
map<int,int > mp[N];
int ask(int l,int r){
    if(l>r) swap(l,r);
    if(mp[l].find(r)!=mp[l].end()) return mp[l][r];
    return mp[l][r]=query(l,r);
}
vector<int> ans;
int pre[N],nxt[N];
void init(int c,int t){
    return ;
}
int finds(int l,int r,int pos,int x,int tp){
    while(l<r){
        int mid;
        if(tp==1) mid=l+r>>1;
        else mid=l+r+1>>1;
        if(ask(pos,mid)>x){
            if(tp==1) r=mid;
            else l=mid;
        } else{
            if(tp==1) l=mid+1;
            else r=mid-1;
        }
    }
    return l;
}
int find0(int n){
//    for(int i=0;i<n;i++){
//        a[i]=ask(0,i);
//    }
//    for(int i=0;i<n;i++)
//    {
//        if(a[i]>0) return i;
//    }
    return finds(0,n-1,0,0,1);
//    for(int i=0;i<n;i++){
//        if(ask(0,i)>0) return i;
//    }
//
//    return 0;
}
int find1(int n,int pos0){
    if(ask(0,pos0)<=1){
        return finds(pos0+1,n-1,pos0,1,1);
    }else{
        return finds(0,pos0-1,pos0,1,2);
    }
}
void del(int wz){

    pre[nxt[wz]]=pre[wz];
    if(pre[wz]<0) return ;
    nxt[pre[wz]]=nxt[wz];
}

void sol(int n,int l,int r,int x){
    if(x==n) return ;
    if(l>r) swap(l,r);
    int t=ask(l,r);
    if(t>x){
        for(int wz=pre[r+1];x<t;wz=pre[wz]){
          //  if(ans[wz]!=-1) continue;
            ans[wz]=x++;
          //  f[l]=wz+1;
            del(wz);
//            if(x==t) break;
        }
     //   while(x<t)x++;
//x=t;
    }
    if(x==n) return ;
//    if(x==4){
//        cerr<<l<<" "<<r<<"\n";
//        return ;
//    }
    if(ask(0,r)>x){
        int tl=finds(0,l-1,r,x,2);
        del(tl);
        ans[tl]=x++;

        sol(n,tl,r,x);
    }else{
        int tr=finds(r+1,n-1,l,x,1);
        del(tr);
        ans[tr]=x++;
        sol(n,l,tr,x);
    }
}
std::vector<int> perm(int n){
    ans.clear();
    for(int i=0;i<n;i++){
        ans.push_back(-1);mp[i].clear();
        pre[i]=i-1;
        nxt[i]=i+1;
    }pre[n]=n-1;

    int x=find0(n);
    ans[x]=0;
    del(x);
    int y=find1(n,x);
    ans[y]=1;
    del(y);
    sol(n,x,y,2);
   // cerr<<a[y]<<"\n";
  //  for(int x:ans) cerr<<x<<" ";
    return ans;
}

