// 喂 俺个炊饼 马飞 
// author@fkxr(lg uid 995934)
// [93,100]
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int leq[30004],feq[30004];
int solve0(int n){
    int l=0,r=n-1;
    for(;l<=r;){
        if(l==r)return l;
        // [1,mid]
        // (mid,r]
        int mid=l+r>>1;
        int k=query(0,mid);
        leq[mid]=k;
        if(k)r=mid;
        else l=mid+1;
    }return -1;
}
vector<int>l,r;
bool cmp(int x,int y){
    if(r[x]!=r[y])return r[x]<r[y];
    return l[x]<l[y];
}
namespace dsu{
    int fa[30004];
    void init(){
        for(int i=0;i<30004;i++)fa[i]=i;
    }
    int find(int x){
        if(fa[x]==x)return x;
        return fa[x]=find(fa[x]);
    }
    void unite(int x,int y){
        x=find(x),y=find(y);
        if(x!=y){
            fa[x]=y;
        }
    }
}
vector<int> solve(vector<int>v1,vector<int>v2,int n){
    l=v1,r=v2;
    vector<int>e;
    for(int i=0;i<n;i++)e.push_back(i);
    sort(e.begin(),e.end(),cmp);
    vector<int>res(n,-1);
    dsu::init();
    for(int i=0;i<n;i++){
        /*for(int k=l[i];;k++){
            if(res[k]==-1){
                res[k]=i;
                break;
            }
        }*/
        int k=dsu::find(l[i]);
        res[k]=i;
        dsu::unite(k,k+1);
    }return res;
}
vector<int> perm(int n) {
    // query 0
    memset(leq,-1,sizeof(leq));
    memset(feq,-1,sizeof(feq));
    map<pair<int,int>,int>mp;
    vector<int>res(n,-1);
    int id0=solve0(n);
    res[id0]=0;
    int lst=query(0,id0);
    for(int i=id0+1;i<n;i++){
        int x;
        if(leq[i]==-1){
            if(i+2>=n)x=query(0,i);
            else{
                leq[i+2]=query(0,i+2);
                if(leq[i+2]==lst){
                    x=leq[i+1]=leq[i]=lst;
                }else x=query(0,i);
            }
        }else x=leq[i];
        if(x!=lst)res[i]=lst;
        lst=x;
        mp[{0,i}]=x;
    }
    lst=query(id0,n-1);
    for(int i=id0-1;~i;i--){
        /*int x=query(i,n-1);*/
        int x;
        if(feq[i]==-1){
            if(i-2<0)x=query(i,n-1);
            else{
                feq[i-2]=query(i-2,n-1);
                if(feq[i-2]==lst){
                    x=feq[i-1]=feq[i]=lst;
                }else x=query(i,n-1);
            }
        }else x=feq[i];
        if(x!=lst)res[i]=lst;
        lst=x;
        mp[{i,n-1}]=x;
    }
    vector<int>vis(n+5,-1);
    vector<int>L(n+5,0);
    vector<int>R(n+5,n-1);
    for(int i=0;i<n;i++){
        if(res[i]!=-1){
            vis[res[i]]=i;
            L[res[i]]=R[res[i]]=i;
        }
    }
    int l=id0,r=id0;
    for(int i=1;i<n;i++){
        if(vis[i]!=-1){
            l=min(l,vis[i]);
            r=max(r,vis[i]);
            if(r-l+1==i+1)continue;
            if(l==0&&r==n-1)break;
            int k;
            if(mp.find({l,r})!=mp.end())k=mp[{l,r}];
            else mp[{l,r}]=k=query(l,r);
            for(int j=i+1;j<k;j++){
                L[j]=max(L[j],l);
                R[j]=min(R[j],r);
            }
        }
    }
    res=solve(L,R,n);
    return res;
}
