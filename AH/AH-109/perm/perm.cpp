#include "perm.h"
#include <bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);++i)
#define for2(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef pair<int,int> P;
const int N = 3e4 + 5;
const int M = 1e5 + 5;
const int mod = 998244353;

int _c;
int a[N],pos[N];
P rnd[N];
int T[N],idx;

void init(int c, int t) {
    _c=c;
    return;
}

int binery(int v,int l,int r,int x,bool ty){//0:[x...(l,r)] 1:[(l,r)...x]
    while(l<r){
        int mid=(l+r+ty>>1);
        if((ty?query(mid,x):query(x,mid))>v) (ty?l=mid:r=mid);
        else (ty?r=mid-1:l=mid+1);
    }
    return l;
}

vector<int> vec;
std::vector<int> perm(int n) {
    vec.resize(n);
    for1(i,0,n-1) vec[i]=a[i]=pos[i]=-1,T[i]=0;
    if(_c==11||_c==12){
        int k=1; a[0]=query(1,n-1);
        for1(i,1,n-2) {
            a[i]=query(i+1,n-1);
            if(a[i]==a[i-1]) break;
            ++k;
        }
        for2(i,n-1,k) a[i]=query(0,i-1);
        for1(i,0,n-1) vec[i]=a[i];
        return vec;
    }
    for1(i,0,n) rnd[i]=P{0,0};
    idx=0;
    pos[0]=binery(0,0,n-1,0,0);
    if(pos[0]>0&&pos[0]<n-1) pos[1]=(query(0,pos[0])==1?
                                    binery(1,pos[0]+1,n-1,pos[0],0):
                                    binery(1,0,pos[0]-1,pos[0],1));
    else if(pos[0]==0) pos[1]=binery(1,pos[0]+1,n-1,pos[0],0);
    else pos[1]=binery(1,0,pos[0]-1,pos[0],1);

    if(n==2){
        vec[pos[0]]=0;
        vec[pos[1]]=1;
        return vec;
    }
    int L=min(pos[0],pos[1]),R=max(pos[0],pos[1]),las=1;
    while(L!=0||R!=n-1){
        int val=query(L,R);
        if(L==0){
            pos[val]=binery(val,R+1,n-1,L,0);
        }else if(R==n-1){
            pos[val]=binery(val,0,L-1,R,1);
        }else{
            pos[val]=(query(0,R)==val?
                    binery(val,R+1,n-1,L,0):
                    binery(val,0,L-1,R,1));
        }
        rnd[++idx]={L,R};
        for1(i,las+1,val-1) T[i]=idx; 
        L=min(L,pos[val]),R=max(R,pos[val]);
        las=val;
    }
    for1(i,0,n-1)
        if(pos[i]!=-1)
            vec[pos[i]]=i;
    if(vec[0]==-1){
        vec[0]=query(1,n-1);
        pos[vec[0]]=0;
    }
    if(vec[n-1]==-1){
        vec[n-1]=query(0,n-2);
        pos[vec[n-1]]=n-1;
    }
    for1(i,0,n-1)
        if(pos[i]==-1){
            while(vec[rnd[T[i]].fi]!=-1) {
                ++rnd[T[i]].fi;
                if(rnd[T[i]].fi>n-1) break;
            }
            vec[rnd[T[i]].fi]=i;
        }
    return vec;
}
/*
T1perm

真没想到人生中第一次写交互题是在省选中

通过q(0,n-2)和q(1,n-1)可以确定0和n-1对应哪一个数
再继续询问q(0,n-3)和q(2,n-1)...
这就解决了特殊性质B

二分找出 0 的位置 pos0
q(0,pos0-1)=1 则 1 在 [pos0+1,n-1] 中，否则在 [0,pos-1] 中

同理二分找出 1 的位置 pos1

令 l=min(pos0,pos1),r=max(pos0,pos1)
q(l,r)=i

则2~i-1的数字一定在[l+1,r-1]中，但不能确定相对顺序
还是二分找出posi
cmin(l,posi),cmax(r,posi)
继续循环下去

直到l=0,r=n-1

是不是过了?
*/
