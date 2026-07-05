#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
int op=0;
void init(int c, int t){
    op=c;
    return;
}
int vis[30005];vector<int>ans;
unordered_map<int,unordered_map<int,int> >mp;
int qry(int l,int r){
    if(!mp[l][r])mp[l][r]=query(l,r);
    return mp[l][r];
}
vector<pair<int,int> >modi[30005];
std::vector<int> perm(int n){
    ans.clear();mp.clear();
    // mp[0][n-1]=n;
    for(int i=1;i<=n;i++)ans.push_back(0);
    for(int i=0;i<=n;i++)modi[i].clear();
    memset(vis,0,sizeof(vis));
    if(op>=9&&op<=10){
        int prea=0;
        for(int i=0;i<n;i++){
            int nowa=qry(0,i);
            if(prea!=nowa){
                ans[i]=prea;
                vis[prea]=1;
                prea=nowa;
            }
        }
        for(int i=1,j=0;i<n;i++)
            if(ans[i]==0){
                while(vis[j])j++;
                ans[i]=j;j++;
            }
        return ans;
    }
    else{
        // int l=0,r=n-1;
        // while(l<r){
        //     int mid=(l+r)/2;
        //     if(qry(0,mid)>0)r=mid;
        //     else l=mid+1;
        // }
        int pos0=0;//vis[0]=1;
        // cout<<pos0<<endl;
        // cout<<"done0";
        int prea=n,prepos=n-1;
        for(int i=n-2;i>=-1;i--){
            if(i==-1){
                ans[0]=0;
                vis[0]=1;
                modi[prea].push_back({i+2,prepos});
                prepos=i;
                prea=0;
                break;
            }
            int nowa=qry(0,i);
            if(nowa!=prea){
                ans[i+1]=nowa;
                vis[nowa]=1;
                modi[prea].push_back({i+2,prepos});
                prepos=i;
                prea=nowa;
            }
            if(nowa==0){
                pos0=i+1;
                break;
            }
        }
        // cout<<"done1";
        prea=qry(pos0,n-1),prepos=pos0;
        for(int i=pos0-1;i>=0;i--){
            int nowa;
            if(i==0)nowa=n;
            else
            nowa=qry(i,n-1);
            if(nowa!=prea){
                ans[i]=prea;
                vis[prea]=1;
                modi[prea].push_back({i+1,prepos-1});
                prepos=i;
                prea=nowa;
            }
        }
        // cout<<"done2";
        for(int i=0,k=0;i<=n+1;i++){
            for(auto v:modi[i])
            for(int j=v.first;j<=v.second;j++){
                while(vis[k])k++;
                ans[j]=k;vis[k]=1;
            }
        }
    }
    return ans;
}