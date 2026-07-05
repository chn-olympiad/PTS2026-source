// The Moon Lights, Thanks The Moon.
#include "perm.h"
#include <bits/stdc++.h>
const int N=30100;
int c,n,zero;
int ans[N],L,R;
int cnt;
long double cehs;
int ccnt;
std::stack<int> tod;
std::map<std::pair<int,int>,int> mp;
void init(int C,int t){
    c=C;
    return;
}
int qry(int l,int r){
    if (mp[{l,r}]) return mp[{l,r}];
    int res=query(l-1,r-1);
    cnt++;
    mp[{l,r}]=res;
    return res;
}
int fd0(){
    int l=1,r=n,res=0;
    while (l<=r){
        int mid=(l+r)/2;
        if (qry(l,mid)>0) res=mid,r=mid-1;
        else l=mid+1;
    }
    return res;
}
std::pair<int,int> fdl(int l,int r,int num){
    std::pair<int,int> res={0,0};
    // std::cerr << "find: [" << l << ", " << r << ", " << num << "] = ";
    int mid=0,val=0;
    if (n>100 and c!=13 and c!=14){
        mid=std::max((l+r)/2,r-(int)cehs-1);
        val=qry(mid,R);
        if (val>num) res={mid,val},l=mid+1;
        else r=mid-1;
    }
    while (l<=r){
        mid=(l+r)/2;
        val=qry(mid,R);
        if (val>num) res={mid,val},l=mid+1;
        else r=mid-1;
    }
    cehs=(cehs*ccnt+(r-res.first+1))*1.0/(ccnt+1);
    ccnt++;
    // std::cerr << "(" << res.first << ", " << res.second << ")\n";
    return res;
}
std::pair<int,int> fdr(int l,int r,int num){
    std::pair<int,int> res={0,0};
    // std::cerr << "find: [" << l << ", " << r << ", " << num << "] = ";
    int mid=0,val=0;
    if (n>100 and c!=13 and c!=14){
        mid=std::min((l+r)/2,l+(int)cehs+1);
        val=qry(L,mid);
        if (val>num) res={mid,val},r=mid-1;
        else l=mid+1;
    }
    while (l<=r){
        mid=(l+r)/2;
        val=qry(L,mid);
        if (val>num) res={mid,val},r=mid-1;
        else l=mid+1;
    }
    cehs=(cehs*ccnt+(res.first-l+1))*1.0/(ccnt+1);
    ccnt++;
    // std::cerr << "(" << res.first << ", " << res.second << ")\n";
    return res;
}
std::vector<int> perm(int N){
    n=N;
    memset(ans,-1,sizeof ans);
    mp.clear();
    while (tod.size()) tod.pop();
    ccnt=cnt=0;
    cehs=0;
    zero=fd0();
    ans[zero]=0;
    L=R=zero;
    int num=1;
    while (1){
        // x.second -> max value+1
        // num      -> number which to find
        if (qry(1,R)>num){
            std::pair<int,int> x=fdl(1,L-1,num);
            ans[x.first]=num;
            for (int i=x.first+1;i<L;i++) tod.push(i);
            while (tod.size() and num<x.second-1){ ///////////why tod.size()<0
                num++;
                ans[tod.top()]=num;
                tod.pop();
            }
            L=x.first;
            num=x.second;
        }
        else {
            std::pair<int,int> x=fdr(R+1,n,num);
            ans[x.first]=num;
            for (int i=x.first-1;i>R;i--) tod.push(i);
            while (tod.size() and num<x.second-1){
                num++;
                ans[tod.top()]=num;
                tod.pop();
            }
            R=x.first;
            num=x.second;
        }
        // for (int i=1;i<=n;i++) std::cerr << ans[i] << " \n"[i==n];
        if (L==1 and R==n) break;
    }
    // for (int i=0;i<n;i++) std::cerr << vis[i] << " \n"[i==n-1];
    // for (int i=1;i<=n;i++) std::cerr << ans[i] << " \n"[i==n];
    // std::cerr << cnt << "\n";
    std::vector<int> ANS;
    ANS.clear();
    for (int i=1;i<=n;i++) ANS.push_back(ans[i]);
    return ANS;
}
