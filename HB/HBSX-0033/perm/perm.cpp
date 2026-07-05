#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,book[30010];
vector<int>ans;
map<int,int>mp[30010];
void add(int x,int y,int n){
    for(int i=x;i<=n;i+=(i&-i)){
        book[i]+=y;
    }
}
int getans(int x){
    if(!x)return 0;
    int cnt=0;
    for(int i=x;i>=1;i-=(i&-i)){
        cnt+=book[i];
    }
    return cnt;
}
int Query(int l,int r){
    if(!mp[l][r])mp[l][r]=query(l,r)+1;
    return mp[l][r]-1;
}
void init(int c,int t){

    return ;
}
vector<int> perm(int n){
    ans.clear();ans.resize(n,-1);
    for(int i=0;i<n;i++)mp[i].clear(),book[i+1]=0;
    for(int i=0;i<n;i++)add(i+1,1,n);
    int id0=0;
    for(int i=0;i<n;i++){
        if(Query(i,i)>0){
            id0=i;
            break;
        }
    }
    ans[id0]=0;add(id0+1,-1,n);
    if(n==1)return ans;
    int l=id0,r=id0,req=1;
    while(l>0||r<n-1){
        int idT=-1,th=-1;
        if(Query(l,n-1)>req){
            int L=r+1,R=n-1;
            while(L<R){
                int mid=(L+R)>>1;
                int t=Query(l,mid);
                if(t>req){th=t,R=mid;}
                else L=mid+1;
            }
            if(th==-1)th=Query(l,L);
            idT=L;
        }
        else{
            int L=0,R=l-1;
            while(L<R){
                int mid=(L+R+1)>>1;
                int t=Query(mid,r);
                if(t>req){th=t,L=mid;}
                else R=mid-1;
            }
            idT=L;
            if(th==-1)th=Query(L,r);
        }
        ans[idT]=req;
        add(idT+1,-1,n);
        l=min(l,idT);r=max(r,idT);
        int tmp=req+1,j=l;
        while(tmp<th){
            int L=j,R=r;
            while(L<R){
                int mid=(L+R)>>1;
                if(getans(mid+1)-getans(L)>0)R=mid;
                else L=mid+1;
            }
            ans[L]=tmp;tmp++;
            add(L+1,-1,n);
        }
        req=th;
    }
    return ans;
}