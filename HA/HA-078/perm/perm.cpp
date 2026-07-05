#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;int f=1;char ch=getchar();
    while(!isdigit(ch)){if(ch=='-') f=-1;ch=getchar();}
    while(isdigit(ch)){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=3e4+5;

void init(int c, int t){
    return;
}
vector<int> ans;
int qry[N],k,res[N],ql[N],qr[N],nl[N],nr[N];
bool vis[N];
struct Z{
    int val;
    pair<int,int> pr;
}s[N];
inline bool cmp(Z a,Z b){
    return a.pr<b.pr;
}
priority_queue<pair<int,int> > pq;
vector<int> perm(int n){
    // memset(qry,0,sizeof(qry));
    // memset(res,0,sizeof(res));
    // memset(ql,0,sizeof(ql));
    // memset(qr,0,sizeof(qr));
    // memset(nl,0,sizeof(nl));
    // memset(nr,0,sizeof(nr));
    ans.clear();
    while(!pq.empty()) pq.pop();
    for(int i=0;i<n;i++){
        vis[i]=0,res[i]=0,qry[i]=0;
        nl[i]=0;nr[i]=n;ql[i]=0;qr[i]=-1;
    }
    int cnt=0;
    k=0;
    qry[n-1]=n;
    for(int i=n-2;i>=0;i--){
        qry[i]=query(0,i);
        if(!qry[i]){
            k=i+1;break;
        }
    }
    for(int i=k;i<n;i++) qry[i]=qry[i]-1;
    for(int i=k;i<n;i++){
        ql[i]=0;qr[i]=-1;
        if(qry[i]!=qry[i-1]){
            ql[i]=qry[i-1]+1;qr[i]=qry[i];
            s[++cnt].pr=make_pair(ql[i],qr[i]);
            s[cnt].val=i;
            for(int j=ql[i];j<=qr[i];j++){
                nl[j]=max(nl[j],0);nr[j]=min(nr[j],i-1);
            }
            // cout<<i<<' '<<ql[i]<<' '<<qr[i]<<endl;
        }
    }
    for(int i=0;i<n;i++) qry[i]=0;
    qry[0]=n;
    for(int i=1;i<=k;i++){
        qry[i]=query(i,n-1);
    }
    for(int i=0;i<=k;i++) qry[i]=qry[i]-1;
    for(int i=k;i>=0;i--){
        ql[i]=0;qr[i]=-1;
        if(qry[i]!=qry[i+1]){
            ql[i]=qry[i+1]+1;qr[i]=qry[i];
            // cout<<qry[i]<<endl;
            s[++cnt].pr=make_pair(ql[i],qr[i]);
            s[cnt].val=i;
            for(int j=ql[i];j<=qr[i];j++){
                if(vis[j]) continue;
                nl[j]=max(nl[j],i+1);nr[j]=min(nr[j],n-1);
            }
            // cout<<i<<' '<<ql[i]<<' '<<qr[i]<<endl;
        }
    }
    res[k]=0;
    vis[0]=1;
    ql[k]=qr[k]=0;
    sort(s+1,s+cnt+1,cmp);
    while(!pq.empty()) pq.pop();
    for(int i=0,it=1;i<n;i++){
        while(it<=cnt&&s[it].pr.first==i) pq.push(make_pair(-s[it].pr.second,s[it].val)),++it;
        if(pq.empty()) continue;
        int tmp=pq.top().second;pq.pop();
        while(res[tmp]||tmp==k) tmp=pq.top().second,pq.pop();
        // cout<<tmp<<' '<<i<<endl;
        res[tmp]=i;vis[i]=1;
    }
    cnt=0;
    for(int i=0;i<n;i++){
        if(!vis[i]) s[++cnt].pr=make_pair(nl[i],nr[i]),s[cnt].val=i;//,cout<<i<<' '<<nl[i]<<' '<<nr[i]<<endl;
    }
    sort(s+1,s+cnt+1,cmp);
    while(!pq.empty()) pq.pop();
    for(int i=0,it=1;i<n;i++){
        while(it<=cnt&&s[it].pr.first==i) pq.push(make_pair(-s[it].pr.second,s[it].val)),++it;
        if(pq.empty()) continue;
        int tmp=pq.top().second;
        if(!res[i]&&i!=k&&!vis[tmp]){
            // cout<<i<<' '<<tmp<<' '<<endl;
            res[i]=tmp;vis[tmp]=1;
            pq.pop();
        }
    }
    for(int i=0;i<n;i++) ans.push_back(res[i]);
    return ans;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
// g++ grader.cpp perm.cpp -o perm -std=c++14 -O2 -Wall
/*
0 1
6 
4 2 3 5 0 1 
*/
// 11:46 finished