#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30005;
struct node{
    int l,r,id;
    bool operator<(const node &tmp)const{
        return r>tmp.r;
    }
};
vector<node>vec[N];
bool used[N];
bool cmp(node a,node b){
    return a.r<b.r;
}
void init(int c,int t){
    //兔旭99
}
vector<int> perm(int n){
    int L,R,l=0,r=n-1;
    vector<int>ans;
    ans.resize(n);
    for(int i=0;i<n;i++)
        ans[i]=-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(l,mid)>0)r=mid;
        else l=mid+1;
    }
    ans[l]=0,used[0]=1,L=R=l;
    // cout<<"zero"<<l<<endl;
    for(int x=1,res=1;x<n;x++){
        // cout<<"now"<<x<<' '<<L<<' '<<R<<' '<<res<<endl;
        if(res!=x){
            for(int i=x;i<res;i++)
                vec[L].push_back({L,R,i});
            x=res-1;
            continue;
        }
        l=0,r=L-1;
        while(l<r){
            int mid=(l+r)>>1;
            if(query(mid+1,R)>x)l=mid+1;
            else r=mid;
        }
        if(query(l,R)>x){
            L=l,ans[l]=x,used[x]=1;
        }
        else{
            l=R+1,r=n-1;
            while(l<r){
                int mid=(l+r)>>1;
                if(query(L,mid)>x)r=mid;
                else l=mid+1;
            }
            R=l,ans[l]=x,used[x]=1;
        }
        res=query(L,R);
    }
    // for(int i=0;i<n;i++){
    //     cout<<"vec"<<i<<":";
    //     for(node x:vec[i])
    //         cout<<x.id<<' ';
    //     cout<<endl;
    // }
    // for(int i=0;i<n;i++)
    //     sort(vec[i].begin(),vec.end(),cmp);
    // cout<<"ans";
    // for(int i=0;i<n;i++)
    //     cout<<ans[i]<<' ';
    // cout<<endl;
    priority_queue<node>q;
    for(int i=0;i<n;i++){
        for(node nd:vec[i])
            q.push(nd);
        if(ans[i]!=-1)continue;
        node tmp=q.top();q.pop();
        ans[i]=tmp.id;
    }
    for(int i=0;i<n;i++)
        vec[i].clear();
    for(int i=0;i<n;i++)
        used[i]=0;
    // cout<<"ans";
    // for(int i=0;i<n;i++)
    //     cout<<ans[i]<<' ';
    // cout<<endl;
    return ans;
}