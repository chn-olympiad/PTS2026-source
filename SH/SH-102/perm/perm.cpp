#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int pre[30010],suf[30010];
bool vis[30010];
void init(int c, int t){
}
std::vector<int> perm(int n){
    int pos=0;
    for(int i=0;i<30005;i++) vis[i]=0,pre[i]=suf[i]=0;
    for(int i=1;i<=n;i++){
        int temp=0;
        if(i+1<=n) temp=query(i,n-1);
        pre[i]=temp;
        if(pre[i]==0){
            pos=i;
            break;
        }
    }
    for(int i=n;i>pos;i--){
        int temp=query(0,i-2);
        suf[i]=temp;
    }
    vector<int>ans,ok;
    vector<pair<int,int>>va,vb;
    ans.resize(n);
    for(int i=1;i<=n;i++){
        if(i==pos){
            ans[i-1]=0;
            vis[0]=1;
            va.push_back({0,i});
        }
        else if(i<pos&&(i==1||pre[i]!=pre[i-1])){
            ans[i-1]=pre[i];
            vis[pre[i]]=1;
            va.push_back({pre[i],i});
        }
    }
    for(int i=n;i>0;i--){
        if(i==pos){
            ans[i-1]=0;
            vis[0]=1;
            vb.push_back({0,i});
        }
        else if(i>pos&&(i==n||suf[i]!=suf[i+1])){
            ans[i-1]=suf[i];
            vis[suf[i]]=1;
            vb.push_back({suf[i],i});
        }
    }
    for(int i=0;i<n;i++){
        if(!vis[i]) ok.push_back(i);
    }
    // cerr<<va.size()<<" "<<vb.size()<<"vvvv\n";
    // for(auto i:va){
    //     cerr<<i.first<<" "<<i.second<<'\n';
    // }
    // cerr<<'\n';
    // for(auto i:vb){
    //     cerr<<i.first<<" "<<i.second<<'\n';
    // }
    // cerr<<'\n';
    int nowa=0,nowb=0;
    while(1){
        if(nowa>=va.size()-1&&nowb>=vb.size()-1){
            break;
        }
        if(va[nowa].first>vb[nowb].first){
            for(int i=va[nowa].second+1;i<va[nowa+1].second;i++){
                ans[i-1]=ok.back();
                //cerr<<i-1<<" "<<ok.back()<<"ssss\n";
                ok.pop_back();
            }
            nowa++;
        }else{
            for(int i=vb[nowb].second-1;i>vb[nowb+1].second;i--){
                ans[i-1]=ok.back();
                //cerr<<i-1<<" "<<ok.back()<<"ssss\n";
                ok.pop_back();
            }
            nowb++;
        }
    }
    return ans;
}