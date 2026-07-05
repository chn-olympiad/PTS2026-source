#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int myN=3e4+10;
struct node{
    int pos,val;
};
bool cmp(node x,node y){
    return x.val>y.val;
}
int flag=0,flagA=0,flagB=0;
int a[15][15],ans[15];
int pre[myN],suf[myN],num[myN],tong[myN],lim[myN];
bool ok;
void init(int c, int t) {
    if(c>=1&&c<=3)flag=1;
    else flag=2;
    if(c==9||c==10)flagA=1;
    if(c==11||c==12)flagB=1;
    return;
}
bool check(int *x,int n){
    if(flag==1){
        for(int i=0;i<n;i++){
            vector<bool> cnt(n+1,0);
            int now=0;
            for(int j=i;j<n;j++){
                cnt[x[j]]=true;
                while(cnt[now])now++;
                if(a[i][j]!=now)return false;
            }
        }
        return true;
    }
    if(flag==2){
        int now=n;
        for(int i=0;i<n;i++){
            now=min(now,x[i]);
            if(pre[i]!=now)return false;
        }
        now=n;
        for(int i=n-1;i>=0;i--){
            now=min(now,x[i]);
            if(suf[i]!=now)return false;
        }
        return true;
    }
}
//vector<int> dfs(int now,int n){
//    if(now==n){
//        if(check(num,n)){
//            vector<int> mv;
//            for(int i=0;i<n;i++)mv.push_back(num[i]);
//            return mv;
//        }
//        vector<int> mv;
//        mv.push_back(-1);
//        return mv;
//    }
//    if(num[now]!=-1)return dfs(now+1,n);
//    for(int i=0;i<n;i++){
//        if(tong[i])continue;
//        if(i<pre[now]||i<suf[now])continue;
//        num[now]=i;
//        tong[i]=true;
//        vector<int> hhh=dfs(now+1,n);
//        if(hhh[0]!=-1)return hhh;
//        num[now]=-1;
//        tong[i]=false;
//    }
//    vector<int> mv;
//    mv.push_back(-1);
//    return mv;
//}
vector<int> perm(int n) {
    if(flag==1){
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                a[i][j]=query(i,j);
            }
        }
        for(int i=0;i<n;i++)ans[i]=i;
        do{
            if(check(ans,n)){
                vector<int> mv;
                for(int i=0;i<n;i++)mv.push_back(ans[i]);
                return mv;
            }
        }while(next_permutation(ans,ans+n));
    }
    if(flag==2){
        for(int i=0;i<=n;i++)tong[i]=0;
        for(int i=0;i<=n;i++)num[i]=-1;
        if(flagA){
            for(int i=0;i<n;i++)pre[i]=0;
            for(int i=0;i<n;i++){
                if(i!=0)
                suf[i]=query(0,i-1);
            }
        }
        else if(flagB){
            for(int i=0;i<n;i++){
                if(i!=(n-1))
                pre[i]=query(i+1,n-1);
                if(i){
                    if(pre[i]==pre[i-1]){
                        for(int j=i+1;j<n;j++){
                            pre[j]=pre[i];
                        }
                        break;
                    }
                }
            }
            for(int i=n-1;i>=0;i--){
                if(i!=0)
                suf[i]=query(0,i-1);
                if(i!=n-1){
                    if(suf[i]==suf[i+1]){
                        for(int j=i-1;j>=0;j--){
                            suf[j]=suf[i];
                        }
                        break;
                    }
                }
            }
        }
        else{
            for(int i=0;i<n;i++){
                if(i!=(n-1))
                pre[i]=query(i+1,n-1);
                if(i!=0)
                suf[i]=query(0,i-1);
            }
        }
        pre[n-1]=0;
        suf[0]=0;
        for(int i=0;i<n;i++){
            if(i==0){
                num[i]=pre[i];
                continue;
            }
            if(pre[i]!=pre[i-1])num[i]=pre[i];
            if(i==(n-1)){
                num[i]=suf[n-1];
                continue;
            }
            if(suf[i]!=suf[i+1])num[i]=suf[i];
        }
        for(int i=0;i<n;i++)lim[i]=max(pre[i],suf[i]);
        for(int i=0;i<n;i++)if(num[i]!=-1)tong[num[i]]=1;
        vector<node> mv;
        for(int i=0;i<n;i++)if(num[i]==-1)mv.push_back(node{i,lim[i]});
        sort(mv.begin(),mv.end(),cmp);
        int now=n-1;
        for(auto x:mv){
            while(tong[now])now--;
            tong[now]=1;
            num[x.pos]=now;
        }
        vector<int> myans;
        for(int i=0;i<n;i++)myans.push_back(num[i]);
        return myans;
    }
}
