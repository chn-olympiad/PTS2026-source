#include "perm.h"
#include<bits/stdc++.h>
#define mkp make_pair
#define pb push_back
#define all(x) x.begin(),x.end()
using namespace std;
map<pair<int,int> ,int> vis;
set<pair<int,int> > st[30009];
bool tag0,tagrdm,tagspe;
void init(int c, int t) {
    if(c==9||c==10) tag0=1;
    else if(c==13||c==14) tagrdm=1;
    else if(c==11||c==12) tagspe=1;
    return;
}
int ret=0,dis=0;
int _query(int x,int y){
    if(vis.count(mkp(x,y))) return vis[mkp(x,y)];
    else{
        ret++;
        int o=query(x,y);
        st[x].insert({y,o});
        return vis[mkp(x,y)]=o;
    }
}
bool _Query(int x,int y,int z){//query(0,y) 是否可能 >z，不可能的话 return 1，可能的话查一下然后变成不是或者就是
    auto it=st[x].lower_bound(mkp(y,-1));
    if(it==st[x].end()){
        if(it!=st[x].begin()) it--;
        auto ano=*it;
        if(ano.second>z) return 0;
        return _query(x,y)<=z;
    }
    auto l=*it;
    if(l.first>=y&&l.second<=z){
        if(!vis.count(mkp(x,y))) dis++;
        return 1;
    }
    else{
        if(it!=st[x].begin()) it--;
        auto ano=*it;
        if(ano.second>z) return 0;
        return _query(x,y)<=z;
    }
}
std::vector<int> perm(int n) {
    ret=0; dis=0;
    vis.clear();
    for(int i=0;i<n;i++) st[i].clear();
    // assert(done.size()<=1);
    int poszero=-1;
    if(!tag0){
        int l=0,r=n-1;
        while(l<=r){
            int mid=(l+r)>>1;
            int x=_query(0,mid);
            if(x) r=mid-1,poszero=mid;
            else l=mid+1;
        }
    }
    else poszero=0;
    assert(poszero>=0);
    vector<int> ans(n);
    for(int i=0;i<n;i++) ans[i]=-1;
    ans[poszero]=0;
    int nowl=poszero,nowr=poszero;
    int nowmex=1;
    queue<int> stval,stplc;
    while(nowmex!=n){
        int lstl=nowl,lstr=nowr,lstmex=nowmex;
        if(nowl==0||_Query(0,nowr,nowmex)){
            if(tagspe){
                nowr++;
                ans[nowr]=nowmex;
                nowmex++;
                continue;
            }
            //nowmex 在 nowr 右侧
            while(1){
                int x;
                nowr++;
                if(tagrdm&&nowr+1<n){
                    nowr++;
                    if(!_Query(nowl,nowr,nowmex)){
                        nowr--;
                    }
                }
                if(!_Query(nowl,nowr,nowmex)){
                    x=_query(nowl,nowr);
                    ans[nowr]=nowmex;
                    for(int j=lstr+1;j<nowr;j++){
                        if(stval.size()) ans[j]=stval.front(),stval.pop();
                        else stplc.push(j);
                    }
                    for(int j=x-1;j>nowmex;j--){
                        if(stplc.size()) ans[stplc.front()]=j,stplc.pop();
                        else stval.push(j);
                    }
                    nowmex=x;
                    break;
                }
            }
        }
        else{
            if(tagspe){
                nowl--;
                ans[nowl]=nowmex;
                nowmex++;
                continue;
            }
            while(1){
                int x;
                nowl--;
                if(tagrdm&&nowl-1>=0){
                    nowl--;
                    if(!_Query(nowl,nowr,nowmex)){
                        nowl++;
                    }
                }
                if(!_Query(nowl,nowr,nowmex)){
                    x=_query(nowl,nowr);
                    ans[nowl]=nowmex;
                    for(int j=lstl-1;j>nowl;j--){
                        if(stval.size()) ans[j]=stval.front(),stval.pop();
                        else stplc.push(j);
                    }
                    for(int j=x-1;j>nowmex;j--){
                        if(stplc.size()) ans[stplc.front()]=j,stplc.pop();
                        else stval.push(j);
                    }
                    nowmex=x;
                    break;
                }
            }
        }
        // cerr<<"---\n";
        // for(int i=0;i<n;i++) cerr<<ans[i]<<" ";
        // cerr<<"\n";
        // cerr<<ret<<"\n";
    }
    // cerr<<"optimize:"<<dis<<"\n";
    // for(int i=0;i<n;i++){
    //     cout<<ans[i]<<" ";
    // }
    // cout<<"\n";
    return ans;
}
