#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define db double
#define ios ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define fi first
#define se second
#define ls u<<1
#define rs u<<1|1
using namespace std;
const int N=30005;
const int mod=1e9+7;
const int inf=0x3f3f3f3f;

int c,T;

void init(int cc, int tt) {
    c=cc,T=tt;
    return;
}
bool vis[N];
vector<int>ans;
vector<int>perm(int n) {
    ans.clear();
    if(c==9||c==10){
        for(int i=1;i<=n;i++)vis[i]=0;
        ans.push_back(0);
        for(int i=1;i<n;i++)ans.push_back(1);
        for(int i=n-2;i>0;i--){
            ans[i+1]=query(0,i);
        }
        int cnt=n-1;
        for(int i=n-1;i>0;i--){
            if(vis[ans[i]]){
                while(vis[cnt])cnt--;
                ans[i]=cnt;
            }
            vis[ans[i]]=1;
        }
        return ans;
    }
    // look for 0
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)>>1;
        if(query(l,mid))r=mid;
        else l=mid+1;
    }
    if(c==11||c==12){
        for(int i=0;i<n;i++)ans.push_back(0);
        bool flag=0;
        int cnt=1;
        while(l>1||r<n-1){
            if(flag){
                int p=query(1,r);
                while(cnt<p)ans[--l]=cnt++;
                flag=0;
                // cout<<l<<' '<<cnt<<'\n';
            }
            else {
                int p=query(l,n-1);
                while(cnt<p)ans[++r]=++cnt;
                flag=1;
                // cout<<r<<' '<<cnt<<'\n';
            }
            flag^=1;
        }
        return ans;
    }
    int cnt=0;
    for(int i=0;i<n;i++){
        if(i==l)ans.push_back(0);
        else ans.push_back(++cnt);
    }
    return ans;
}
//♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿
//♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿♿
//🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤🀤
//🙉🙉🙉🙉🙉🙉🙉🙉🙉🙉🙉🙉
//a pair of 🐯 🐯
// 2 🦈 🦈
//🔨🔨🔨🔨🔨🔨🔨🔨🔨🔨