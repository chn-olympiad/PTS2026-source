#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
const int N=30010;
int qry[N],mn[N],mx[N],ans[N];
bool used[N],ok[N];
vector<int> perm(int n){
    int cur;
    for(int i=0;i<=n-1;i++){
        mn[i]=0;
        mx[i]=n-1;
        used[i]=ok[i]=0;
    }
    int lst=n;
    for(cur=n-1;cur>=0;cur--){
        qry[cur]=cur?query(0,cur-1):0;
        if(lst!=qry[cur]){
            used[cur]=1;
            ok[qry[cur]]=1;
            ans[cur]=qry[cur];
        }
        if(!qry[cur]) break;
        mx[qry[cur]-1]=cur-1;
        lst=qry[cur];
    }
    lst=n;
    for(int i=0;i<cur;i++){
        qry[i]=query(i+1,n-1);
        if(lst!=qry[i]){
            used[i]=1;
            ok[qry[i]]=1;
            ans[i]=qry[i];
        }
        mn[qry[i]-1]=i+1;
        lst=qry[i];
    }
    for(int i=n-2;i>=0;i--){
        mx[i]=min(mx[i],mx[i+1]);
        mn[i]=max(mn[i],mn[i+1]);
    }
    int l=cur,r=cur;
    for(int i=1;i<n;i++){
        if(ok[i]) continue;
        while(l>=0){
            if(used[l]) l--;
            else break;
        }
        while(r<=n-1){
            if(used[r]) r++;
            else break;
        }
        if(l>=mn[i]&&l<=mx[i]){
            ans[l]=i;
            l--;
        }else{
            ans[r]=i;
            r++;
        }
    }
    vector<int> lis;
    for(int i=0;i<n;i++) lis.push_back(ans[i]);//,printf("%d ",ans[i]);
    // putchar('\n');
    return lis;
}
//9:20 100pts.