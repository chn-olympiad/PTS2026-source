#include "perm.h"
using namespace std;
int C,T;
vector<int> a;
map<pair<int,int>,int> fastq;
int nxt[30009];
int Find(int u){return (nxt[u]==u?u:(nxt[u]=Find(nxt[u])));}
void init(int c,int t){
    C=c,T=t;
}
int quer(int l,int r){
    if(fastq.find(make_pair(l,r))!=fastq.end()) return fastq[make_pair(l,r)];
    return fastq[make_pair(l,r)]=query(l,r);
}
vector<int> perm(int n){
    fastq.clear();
    a.resize(n);
    for(int i=0;i<n;i++) a[i]=-1,nxt[i]=i;
    nxt[n]=n;
    int pos=n-1;
    if(C==9||C==10) pos=0;
    else{
        int l=0,r=n-2;
        while(l<=r){
            int mid=(l+r)/2;
            if(quer(0,mid)) pos=mid,r=mid-1;
            else l=mid+1;
        }
    }
    a[pos]=0;
    nxt[pos]=pos+1;
    int l=pos,r=pos;
    if(C==11||C==12){
        for(int i=1;i<n;i++)
            if(r>=n-1||quer(l,r+1)<=i) a[--l]=i;
            else a[++r]=i;
        return a;
    }
    for(int i=1;i<n;){
        int pos;
        if(query(l,n-1)>i){
            int lb=r+1,rb=n-2;
            pos=n-1;
            while(lb<=rb){
                int mid=(lb+rb)/2;
                if(quer(l,mid)>i) pos=mid,rb=mid-1;
                else lb=mid+1;
            }
            r=pos;
            a[r]=i;
            nxt[r]=Find(r+1);
        }else{
            int lb=l-1,rb=1;
            pos=0;
            while(lb>=rb){
                int mid=(lb+rb)/2;
                if(quer(mid,r)>i) pos=mid,rb=mid+1;
                else lb=mid-1;
            }
            l=pos;
            a[l]=i;
            nxt[l]=Find(l+1);
        }
        int cur=Find(l),v=quer(l,r); i++;
        while(cur<=r&&i<v)
            a[cur]=(i++),cur=(nxt[cur]=Find(cur+1));
    }
    return a;
}
