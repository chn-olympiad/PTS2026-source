#include "perm.h"
#include<bits/stdc++.h>
#define pl pair<int,int>
#define mk make_pair
#define fi first
#define se second
using namespace std;
const int M=3e4+5;
int _,T,cnt,lst,vis[M];
vector<int>ans,vec1,vec2,lft;
pl a[M],b[M];
int pt1,pt2;
void init(int c, int t){
    _=c,T=t;
}
std::vector<int> perm(int n){
    ans.clear();cnt=0;lst=n-1;
    vec1.clear();vec2.clear();
    lft.clear();
    memset(vis,0,sizeof(vis));
    pt1=pt2=0;
    a[0]=mk(-1,n);
    for(int i=1;i<n;i++){
        int tmp=query(i,n-1);cnt++;
        if(tmp!=a[pt1].se)a[++pt1]=mk(i-1,tmp),vis[tmp]=1;
        if(tmp==0){
            lst=i-1;//the position of zero
            break;
        }
    }
    if(a[pt1].se!=0)a[++pt1]=mk(lst,0),vis[0]=1;
    b[0]=mk(n,n);
    // assert(lst>=0);
    for(int i=n-2;i>=lst;i--){
        int tmp=query(0,i);cnt++;
        if(tmp!=b[pt2].se)b[++pt2]=mk(i+1,tmp),vis[tmp]=1;
        // assert(tmp!=0);
    }
    for(int i=n-1;i>=0;i--){
        if(!vis[i])lft.emplace_back(i);
    }
    // cout<<a[pt1].first<<" "<<a[pt1].second<<"\n";
    vec1.emplace_back(0);pt1--;
    for(int i=lst-1,j=lst+1;i>=0||j<n;){
        if(a[pt1].se<b[pt2].se){
            // assert(pt1>0);
            while(i>a[pt1].fi){
                vec1.emplace_back(lft.back());
                lft.pop_back();
                i--;
            }
            vec1.emplace_back(a[pt1].se);
            pt1--;i--;
        }else{
            while(j<b[pt2].fi){
                vec2.emplace_back(lft.back());
                lft.pop_back();
                j++;
            }
            vec2.emplace_back(b[pt2].se);
            pt2--;j++;
        }
    }
    reverse(vec1.begin(),vec1.end());
    for(int x:vec2)vec1.emplace_back(x);
    // assert(vec1.size()==n);
    // for(int x:vec1)cout<<x<<" ";
    // cout<<"\n";
    // assert(cnt<=n);
    return vec1;
}