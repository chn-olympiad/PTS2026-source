#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+9;
typedef pair<int,int> P;
map<P,int> mp;
int ml,mr,ct,csd,ps[N],ctq,vl[N],mn,fa[N];
P pf[N];
void init(int c,int t){csd=c;}
bool bh(int x,P y){return y.first<=x&&y.second>=x;}
int qry(P x){//can think more(no need)
    if(mp.count(x))return mp[x];
    ctq++;
    return mp[x]=query(x.first,x.second);
}
int srcl(int x){
    int l=0,r=ml-1,md;
    while(l<r){
        if(qry({md=(l+r+1)/2,mr})>x)l=md;
        else r=md-1;
    }
    return r;
}
int srcr(int x){
    int l=mr+1,r=mn-1,md;
    while(l<r){
        if(qry({ml,md=(l+r)/2})>x)r=md;
        else l=md+1;
    }
    return l;
}
int fd(int x){return fa[x]==x?x:fa[x]=fd(fa[x]);}
vector<int> perm(int n){//grader.cpp too slow to check big data
    mp.clear();ctq=0;mn=n;
    for(int i=0;i<n;i++)
        vl[i]=ps[i]=-1,pf[i]={0,n-1},fa[i]=i;
    if(csd==9||csd==10)ps[0]=0;
    else{
        int l=0,r=n-1,md;
        while(l<r){
            if(qry({0,md=(l+r)/2}))r=md;
            else l=md+1;
        }
        ps[0]=l;
    }
    vl[ml=mr=ps[0]]=0;fa[ps[0]]=ps[0]+1;
    for(ct=1;ct<n;ct++){
        if(ml==0&&mr==n-1)break;
        if(csd==11||csd==12){
            if(ml&&qry({0,mr})>ct)ps[ct]=--ml;
            else ps[ct]=++mr;
            vl[ps[ct]]=ct;fa[ps[ct]]=ps[ct]+1;
            continue;
        }
        if(qry({ml,mr})>ct){pf[ct]={ml,mr};continue;}
        if(ml&&qry({0,mr})>ct)ml=ps[ct]=srcl(ct);
        else mr=ps[ct]=srcr(ct);
        vl[ps[ct]]=ct;fa[ps[ct]]=ps[ct]+1;
    }
    vector<int>ans;
    for(int i=0;i<n;i++)if(ps[i]==-1)
        vl[ps[i]=fd(pf[i].first)]=i,fa[ps[i]]=ps[i]+1;
    for(int i=0,j=0;i<n;i++)ans.push_back(vl[i]);
    return ans;
}
