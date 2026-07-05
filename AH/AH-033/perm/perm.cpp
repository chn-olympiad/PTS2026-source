#include<bits/stdc++.h>
#include "perm.h"
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define N 30005
using namespace std;
int u[N],l[N],r[N],ul[N],ur[N],t;
void init(int c,int t){}
bool dfs(int k){
    if(k==t)return true;
    rep(i,l[k],r[k]){
        bool tmp=(u[i]==k);
        if((u[i]==-1&&k<=ur[i]&&k>=ul[i])||tmp){
            u[i]=k;
            if(dfs(k+1))return true;
            if(!tmp)u[i]=-1;
        }
    }return false;
}vector<int>perm(int n){
    t=n;int L=0,R=n-1,last=-1,k;
    vector<int>ans(n,n);
    unordered_map<int,int>mp;
    rep(i,0,n-1)u[i]=-1,ul[i]=l[i]=0,ur[i]=r[i]=n-1;
    u[ans[0]=l[0]=r[0]=query(1,n-1)]=0,ul[ans[0]]=ur[ans[0]]=0;
    u[ans[n-1]=l[n-1]=r[n-1]=query(0,n-2)]=n-1,ul[ans[n-1]]=ur[ans[n-1]]=n-1;
    if(ans[R]<ans[L])L++;else R--;
    while(L<R){
        if(last==0||last==n-1)last=-1;
        if(last==-1&&L==1)k=ans[0];
        else if(last==-1&&L==0)k=ans[n-1];
        else if(mp[L*n+R])k=mp[L*n+R];
        else mp[L*n+R]=k=query(L,R);
        rep(j,0,k-1)ul[j]=L,ur[j]=R;
        if(u[k]==-1||last==-1){
            if(last!=-1)ans[u[k]=last]=l[last]=r[last]=k;
            if(last!=-1&&last==L-1)--L;
            else if(last==R+1)++R;
            if((ans[R]<ans[L]||last==L-1)&&last!=R+1)last=L++;
            else last=R--;
        }else{
            l[last]=k+1;
            per(j,n-1,k+1)if(u[j]!=-1)r[last]=j-1;else break;
            if(last==L-1)last=L++;else last=R--;
        }
    }rep(i,0,n-1)if(ans[i]!=n)l[i]=r[i]=ans[i],u[ans[i]]=ul[ans[i]]=ur[ans[i]]=i;
    dfs(0);rep(i,0,n-1)ans[u[i]]=i;
    return ans;
}
