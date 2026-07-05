#include "perm.h"
#include<bits/stdc++.h>

const int Maxn=30005;
int ncid,vl[Maxn],vr[Maxn];
void init(int c, int t) {
    ncid=c;
    return;
}
struct node{
    int id,val;
    node(int _id=0,int _val=0){id=_id;val=_val;}
    bool operator>(const node &u)const{return val>u.val;}
};
std::priority_queue<node,std::vector<node>,std::greater<node> > q;
std::vector<int> G[Maxn];
int N;
std::map<std::pair<int,int>,int> s;
int Myquery(int l,int r){
    if (l==0&&r==N-1) return N;
    std::pair<int,int> a=std::make_pair(l,r);
    if (s.count(a)) return s[a];
    return s[a]=query(l,r);
}
// namespace sub1{
//     int ans[Maxn];bool vis[Maxn];
//     std::vector<int> work(int n){
//         std::vector<int> res;s.clear();ans[0]=1;
//         for(int i=0;i<n;++i) vis[i]=0;
//         for(int i=0;i<n;++i) res.push_back(i==0?0:-1);
//         for(int i=1;i<n;++i) ans[i]=Myquery(0,i);
//         for(int i=1;i<n;++i) if (ans[i]!=ans[i-1]) res[i]=ans[i-1];
//         for(int i=0;i<n;++i) if (res[i]!=-1) vis[res[i]]=1;
//         int p=0;
//         for(int i=0;i<n;++i) if (!vis[i]){
//             while(res[p]!=-1) ++p;
//             res[p++]=i;
//         }
//         return res;
//     }
// }
// namespace sub2{
//     std::vector<int> work(int n){
//         std::vector<int> res;s.clear();
//         for(int i=0;i<n;++i) res.push_back(-1);
//         int L=-1,R=n-1,lst=-1;
//         while(L+1<R){
//             int mid=(L+R)/2;int tmp=Myquery(0,mid);
//             if (tmp>0) R=mid,lst=tmp;
//             else L=mid; 
//         }
//         res[L=R]=0;
//         for(int i=1;i<n;++i){
//             if (L==0) res[++R]=i;
//             else if (R==n-1) res[--L]=i;
//             else if (n-R>L+1){
//                 if (Myquery(L,R+1)>i) res[++R]=i;
//                 else res[--L]=i;
//             }
//             else{
//                 if (Myquery(L-1,R)>i) res[--L]=i;
//                 else res[++R]=i;
//             }
//         }
//         return res;
//     }
// }
namespace sub3{
    std::vector<int> work(int n){
        std::vector<int> res;s.clear();
        for(int i=0;i<n;++i) res.push_back(-1);
        for(int i=0;i<n;++i) vl[i]=0,vr[i]=n-1;
        int now=1,mid=0;

        int lst=Myquery(0,n-1);
        for(int i=n-2;~i;--i){
            int now=Myquery(0,i);
            if (lst!=now){
                vl[now]=vr[now]=i+1;
                for(int j=now+1;j<lst;++j) vr[j]=std::min(vr[j],i+1);
            }
            lst=now;if (now==0){mid=i+1;break;}
        }
        lst=Myquery(mid,n-1);
        for(int i=1;i<lst;++i) vl[i]=std::max(vl[i],mid);
        for(int i=mid-1;i;--i){
            int now=Myquery(i,n-1);
            if (lst!=now){
                vl[lst]=vr[lst]=i;
                for(int j=lst+1;j<now;++j) vl[j]=std::max(vl[j],i);
            }
            lst=now;
        }
        while(q.size()) q.pop();
        for(int i=0;i<n;++i) G[i].clear();
        for(int i=0;i<n;++i) G[vl[i]].push_back(i);
        for(int i=0;i<n;++i){
            for(int id:G[i]) q.push(node(id,vr[id]));
            auto a=q.top();q.pop();
            res[i]=a.id;
        }
        return res;
    }
}
std::vector<int> perm(int n){
    N=n;return sub3::work(n);
}
