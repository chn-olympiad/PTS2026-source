#include "perm.h"
// #include<iostream>
using namespace std;
const int MAXN=3e4+5;

void init(int c, int t) {
    return;
}
int fa[MAXN][2];
int getf(int x,int id){
    if(fa[x][id]==x){
        return x;
    }
    return fa[x][id]=getf(fa[x][id],id);
}
void merge(int x,int y,int id){
    int fax=getf(x,id);
    int fay=getf(y,id);
    if(fax==fay){
        return;
    }
    fa[fax][id]=fay;
}
vector<int> perm(int n) {
    // cerr<<"perm:"<<n<<"\n";
    vector<int> ans(n);
    vector<int> tmp1(n),tmp2(n);
    int ze=n-1;
    int nowl=-1,nowr=-1;
    // cerr<<"isle:"<<(isle)<<" "<<ze<<"\n";
    for(int i=0;i<n;i++){
        fa[i][0]=fa[i][1]=i;
    }
    tmp1[0]=tmp2[n-1]=n;
    for(int i=1;i<n;i++){
        tmp1[i]=query(i,n-1);
        if(tmp1[i]==0){
            ze=i-1;
            break;
        }
    }
    if(ze>0){
        merge(ze,ze-1,0);
    }
    if(ze<n-1){
        merge(ze,ze+1,1);
    }
    for(int i=ze;i<n-1;i++){
        tmp2[i]=query(0,i);
    }
    nowl=nowr=ze;
    // cerr<<"tmp1:";
    // for(int i=0;i<n;i++){
    //     cerr<<tmp1[i]<<" ";
    // }
    // cerr<<"\n";
    // cerr<<"tmp2:";
    // for(int i=0;i<n;i++){
    //     cerr<<tmp2[i]<<" ";
    // }
    // cerr<<"\n";
    int ld=tmp1[nowl],rd=tmp2[nowr];
    int used=0;
    while((nowl!=0)||(nowr!=n-1)){
        // cerr<<nowl<<" "<<nowr<<"\n";
        if(nowr==n-1||ld<rd){
            nowl--;
            for(;nowl>=0;nowl--){
                if(tmp1[nowl]!=tmp1[nowl+1]){
                    break;
                }
            }
            ld=tmp1[nowl];
            // cerr<<"###"<<nowl<<" "<<nowr<<"\n";
            for(int k=getf(nowl,1);k<=nowr;k=getf(k+1,1)){
                ans[k]=++used;
                if(k>0){
                    merge(k,k-1,0);
                }
                if(k<n-1){
                    merge(k,k+1,1);
                }
                if(used==min(ld-1,rd-1)){
                    break;
                }
            }
            ld=tmp1[nowl];
        }else{
            nowr++;
            for(;nowr<n;nowr++){
                if(tmp2[nowr]!=tmp2[nowr-1]){
                    break;
                }
            }
            rd=tmp2[nowr];
            for(int k=getf(nowr,0);k>=nowl;k=getf(k-1,0)){
                // if(ans[k]!=0||k==ze){
                //     continue;
                // }
                // cerr<<k<<"\n";
                ans[k]=++used;
                if(k>0){
                    merge(k,k-1,0);
                }
                if(k<n-1){
                    merge(k,k+1,1);
                }
                if(used==min(ld-1,rd-1)){
                    break;
                }
            }
        }
    }
    // cerr<<"ans1:";
    for(int i=0;i<n;i++){
        // cerr<<ans[i]<<" ";
        if(ans[i]==0&&i!=ze){
            ans[i]=++used;
        }
    }
    // cerr<<"\n";
    // cerr<<"ans2:";
    // for(int i=0;i<n;i++){
    //     cerr<<ans[i]<<" ";
    // }
    // cerr<<"\n";
    return ans;
}
