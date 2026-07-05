#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int flagA,flagB;
void init(int c, int t){
    if(c==9||c==10) flagA=1;
    if(c==11||c==12) flagB=1;
    return ;
}
std::vector<int> perm(int n){
    vector<int> ans(n),used(n);
    set<int> place;
    for(int i=0;i<n;i++){
        place.insert(i);
    }
    int l=0,r=n-1,cur=0;
    if(flagA){
        l=0,r=-1;
        cur=1;
    }
    while(l<=r){
        int mid=l+r>>1;
        int qans=query(0,mid);
        if(qans!=0) {
            r=mid-1;
        }else {
            l=mid+1;
        }
        if(l>r) {
            cur=query(0,l);
        }
    }
    if(flagB){
        r=l;ans[l]=0;int cnt=1;
        while(l!=0||r!=n-1){
            if(l==0) {
                ans[++r]=cnt;
                continue;
            }
            if(r==n-1){
                ans[--l]=cnt;
                continue;
            }
            if(query(l-1,r)==cnt+1) ans[--l]=cnt;
            else ans[++r]=cnt;
            ++cnt;
        }
        return ans;
    }
    int pos=(cur==1?0:1);
    int lft=l,rht=l,lst=1;
    place.erase(l);ans[l]=0;
    while(lft!=0||rht!=n-1){
        if(pos==1){
            int me=(rht==n-1?n:query(0,rht));
            while(1){
                --lft;
                int cur=query(lft,rht);
                if(cur!=lst){
                    ans[lft]=lst;//cout<<"place "<<cur-1<<' '<<lft<<'\n';
                    place.erase(lft);
                    for(int j=lst+1;j<=cur-1;j++){
                        int p=*place.upper_bound(lft);
                        place.erase(p);ans[p]=j;
                    }
                    lst=cur;
                }
                if(lst==me) break;
            }
        }else{
            int me=(lft==0?n:query(lft,n-1));
            while(1){
                ++rht;
                int cur=query(lft,rht);
                if(cur!=lst){
                    ans[rht]=lst;
                    place.erase(rht);
                    for(int j=lst+1;j<=cur-1;j++){
                        int p=*prev(place.lower_bound(rht));
                        place.erase(p);ans[p]=j;
                    }
                    lst=cur;
                }
                if(lst==me) break;
            }
        }
        pos^=1;
    }
    return ans;
}
// int main(){
//     // freopen("perm.in","r",stdin);
//     // freope("perm.out","w",stdout);
//     return 0;
// }
