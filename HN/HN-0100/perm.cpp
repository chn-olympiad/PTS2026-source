#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int n,m,typ,a[N],vis[N];
int query(int l,int r);
void init(int c,int t){typ=c;return;}
vector<int>perm(int n){
    memset(a,-1,sizeof(a));
    memset(vis,0,sizeof(vis));
    int lt=0,rt=n-1;
    while(lt<rt){
        int mid=lt+rt>>1;
        if(query(lt,mid))rt=mid;
        else lt=mid+1;
    }
    int pos=lt,now=1;a[pos]=0,vis[0]=1;
    if(typ==11||typ==12){
        while(lt!=0||rt!=n-1){
            if(lt==0)a[rt+1]=now,vis[now]=1,rt++;
            else if(rt==n-1)a[lt-1]=now,vis[now]=1,lt--;
            else{
                if(query(lt-1,rt)>now)a[lt-1]=now,vis[now]=1,lt--;
                else a[rt+1]=now,vis[now]=1,rt++;
            }
            now++;
        }
        vector<int>ans;
        for(int i=0;i<n;i++)ans.push_back(a[i]);
        return ans;
    }
    while(lt!=0||rt!=n-1){
        if(query(lt,n-1)>now){
            int l=rt,r=n,res=0;
            while(l+1<r){
                int mid=l+r>>1,tmp=query(lt,mid);
                if(tmp>now)r=mid,res=tmp;
                else l=mid;
            }
            a[r]=now,vis[now]=1,rt=r;
            int kk=lt;
            for(int i=now+1;i<res;i++){
                while(a[kk]!=-1)kk++;
                a[kk]=i,vis[i]=1,kk++;
            }
            now=res;
        }
        else{
            int l=-1,r=lt,res=0;
            while(l+1<r){
                int mid=l+r>>1,tmp=query(mid,rt);
                if(tmp>now)l=mid,res=tmp;
                else r=mid;
            }
            a[l]=now,vis[now]=1,lt=l;
            int kk=lt;
            for(int i=now+1;i<res;i++){
                while(a[kk]!=-1)kk++;
                a[kk]=i,vis[i]=1,kk++;
            }
            now=res;
        }
    }
    queue<int>q;
    for(int i=0;i<n;i++)if(!vis[i])q.push(i);
    for(int i=0;i<n;i++)if(a[i]==-1)a[i]=q.front(),q.pop();
    vector<int>ans;
    for(int i=0;i<n;i++)ans.push_back(a[i]);
    return ans;
}
