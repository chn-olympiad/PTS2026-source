#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t) {
    C=c;
    return;
}
set<int>pos,val;
vector<int>subA(int n){
    vector<int>res(n);
    val.clear();
    for(int i=1;i<n;i++)val.insert(i);
    int nowmex=1;
    for(int i=1;i<n;i++){
        int m=query(0,i);
        if(m==nowmex){
            continue;
        }
        res[i]=nowmex;
        val.erase(nowmex);
        nowmex=m;
    }
    for(int i=1;i<n;i++){
        if(!res[i]){
            res[i]=*val.begin();
            val.erase(val.begin());
        }
    }
    return res;
}
#define pii pair<int,int>
map<pii,int>mp;
int ask(int l,int r){
    pii x=make_pair(l,r);
    if(mp.count(x))return mp[x];
    else return mp[x]=query(l,r);
}
int get0(int n){
    int l=0,r=n-1,res=-1;
    while(l<=r){
        int mid=(l+r)>>1;
        if(mid<=(n-1)/2){
            if(ask(0,mid)){
                res=mid;
                r=mid-1;
            }else{
                l=mid+1;
            }
        }else{
            if(ask(mid,n-1)){
                res=mid;
                l=mid+1;
            }else{
                r=mid-1;
            }
        }
    }
    return res;
}
void prt(int n,vector<int>&res,int l,int r,int L,int R){
    while(1){
        auto it_val=val.lower_bound(L);
        if(it_val==val.end()||*it_val>R)return;
        auto it_pos=pos.lower_bound(l);
        res[*it_pos]=*it_val;
        val.erase(it_val);
        pos.erase(it_pos);
    }
}
vector<int>subB(int n){
    vector<int>res(n);
    mp.clear();
    int l=get0(n),r=l;
    res[l]=0;
    int i=1;
    while(l>0||r<n-1){
        if(l==0||ask(0,r)==i){
            res[++r]=i;
        }else{
            res[--l]=i;
        }
        ++i;
    }
    return res;
}
vector<int>perm(int n){
    if(C==9||C==10){
        return subA(n);
    }
    if(C==11||C==12){
        return subB(n);
    }
    vector<int>res(n);
    mp.clear();
    pos.clear(),val.clear();
    for(int i=0;i<n;i++)pos.insert(i),val.insert(i);
    int l=get0(n),r=l;
    bool tag=(l>(n-1)/2);
    res[l]=0,pos.erase(l),val.erase(0);
    int nowmex=1;
    while(l>0||r<n-1){
        if(l==0)goto tag1;
        if(r==n-1)goto tag2;
        if(!tag){
            if(query(0,r)==nowmex)goto tag1;
            else goto tag2;
        }else{
            if(query(l,n-1)==nowmex)goto tag2;
            else goto tag1;
        }
        tag1:
        while(1){
            int tmp=ask(l,++r);
            if(tmp==nowmex)continue;
            res[r]=nowmex;
            val.erase(nowmex);
            pos.erase(r);
            prt(n,res,l,r,nowmex+1,tmp-1);
            nowmex=tmp;
            break;
        }
        continue;
        tag2:
        while(1){
            int tmp=ask(--l,r);
            if(tmp==nowmex)continue;
            res[l]=nowmex;
            val.erase(nowmex);
            pos.erase(l);
            prt(n,res,l,r,nowmex+1,tmp-1);
            nowmex=tmp;
            break;
        }
        continue;
    }
    return res;
}
//非传统题还是太牛了 2026:Interaction!
//15+21.464466094+20+23.00145788=79.465923974
//理论上界可能是这个东西：n+(n/2)+1，按照上界算的。
//应该卡不满吧，随机数据表现应该还可以，因为我写不动SPJ了，随机数据 n=3000 时操作 3022，n=5000 时操作 5026。

/*
d1t1 的 NTT 送走了我，48->8，所以 day2 要翻 40（笑）
d2t1 的 2n 做法疑似太过简单以至于人人都会（我好像只用1.5h）
要退役了。
再见世界。
*/