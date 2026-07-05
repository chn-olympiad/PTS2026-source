#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30005;
int C,pos,L,R;
int vis[N],use[N];
mt19937 rnd(time(0));
int rd(int l,int r){
    return rnd()%(r-l+1)+l;
}
void init(int c, int t) {
    C=c;
    return;
}
unordered_map<int,int>qry[N];
int q(int l,int r){
    //cout<<l<<" "<<r<<endl;
    if(qry[l].count(r))return qry[l][r];
    return qry[l][r]=query(l,r);
}
int tree[N];
void add(int x){
    x++;
    for(int i=x;i<N;i+=(i&(-i)))tree[i]++;
}
int query(int x){
    x++;int ans=0;
    for(int i=x;i;i-=(i&-i))ans+=tree[i];
    return ans;
}
vector<int>a;
std::vector<int> perm(int n) {
    for(int i=0;i<n;i++)qry[i].clear();
    memset(tree,0,sizeof(tree));
    a.clear();memset(vis,0,sizeof(vis));memset(use,0,sizeof(use));
    a.resize(n);

    int l=0,r=n-1,ans,mid,nxt,tmp;
    while(l<=r){
        mid=(l+r)>>1;
        if(q(0,mid)>0){
            ans=mid;r=mid-1;
        }
        else l=mid+1;
    }
    pos=ans;a[pos]=0;int lst=1;
    L=R=pos;use[0]=pos+1;vis[pos]=1;
    for(int i=1;i<n;i++){
        if(L==0&&R==n-1)break;
        //cout<<"RD "<<lst<<" "<<L<<" "<<R<<endl;
        if(L!=0&&q(0,R)>lst){
            l=0,r=L-1;
            if(C<9||C>14||C==11||C==12){
                for(int j=L-1;j>=0;j--){
                    tmp=q(j,R);
                    if(tmp>lst){
                        ans=j;nxt=tmp;break;
                    }
                }
            }
            else{
                while(l<=r){
                    mid=(l+r)>>1;
                    tmp=q(mid,R);
                    if(tmp>lst){
                        ans=mid;l=mid+1;
                        nxt=tmp;
                    }
                    else r=mid-1;
                }    
            }
            vis[ans]=1;use[lst]=ans+1;
            a[ans]=lst;lst=nxt;L=ans;
            
        }
        else{
            l=R+1,r=n-1;
            if(C<9||C>14||C==11||C==12){
                for(int j=R+1;j<n;j++){
                    tmp=q(L,j);
                    if(tmp>lst){
                        ans=j;nxt=tmp;break;
                    }
                }    
            }
            else{
                while(l<=r){
                    mid=(l+r)>>1;
                    tmp=q(L,mid);
                    if(tmp>lst){
                        ans=mid;r=mid-1;
                        nxt=tmp;
                    }
                    else l=mid+1;
                }    
            }
            
            vis[ans]=1;use[lst]=ans+1;
            a[ans]=lst;lst=nxt;R=ans;
        }
    }
    lst=0,L=pos,R=pos;
    for(int i=0;i<n;i++){
        if(use[i]){
            L=min(L,use[i]-1);
            R=max(R,use[i]-1);
            add(use[i]-1);
            continue;
        }
        l=L,r=R,mid,ans;
        while(l<=r){
            mid=(l+r)>>1;
            if(query(mid)-query(L-1)!=mid-L+1){
                ans=mid;r=mid-1;
            }
            else l=mid+1;
        }
        use[i]=ans+1;
        a[use[i]-1]=i;
        add(use[i]-1);
    }
   // for(auto i:a)cout<<i<<" ";cout<<endl;
    return a;
}
