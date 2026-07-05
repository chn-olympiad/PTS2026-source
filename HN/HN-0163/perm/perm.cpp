#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int d;
int C=0;
void init(int c, int t) {
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    if(c<=8)d=3;
    else d=120;
    // d=0;
    C=c;
    return;
}
int pos[100005];
vector<int> perm(int n) {
    for(int i=0;i<n;i++)pos[i]=-1;
    
    int lt=-1,rt=n;
    if(C==9||C==10)rt=0;
    else{
        while(lt+1<rt){
            int mid=(lt+rt)>>1;
            if(query(0,mid)!=0)rt=mid;
            else lt=mid;
        }
    }
    
    int l=rt,r=rt;
    vector<int> ans;
    ans.resize(n,-1);
    ans[rt]=0;
    pos[0]=rt;
    int L=rt,R=rt;
    for(int i=1;i<n;){
        int len=1;
        bool ff=0;
        while(len<=d){
            if(l-len>=0){
                int x=query(max(0,l-len),min(n-1,r));
                if(x>i){
                    ans[l-len]=i;
                    pos[i]=l-len;
                    l=l-len;
                    i=x;
                    ff=1;
                    break;
                }
            }
            if(r+len<n){
                int x=query(max(0,l),min(n-1,r+len));
                if(x>i){
                    ans[r+len]=i;
                    pos[i]=r+len;
                    r=r+len;
                    i=x;
                    ff=1;
                    break;
                }
            }
            len++;
        }if(ff)continue;
        lt=len-1,rt=l+1;
        int x=0;
        while(lt+1<rt){
            int mid=(lt+rt)>>1;
            int y=query(l-mid,r);
            if(y>i)rt=mid,x=y;
            else lt=mid;
        }
        if(rt!=l+1){
            ans[l-rt]=i;
            pos[i]=l-rt;
            l=l-rt;
            i=x;
            continue;
        }
        lt=len-1,rt=n-r;
        x=0;
        while(lt+1<rt){
            int mid=(lt+rt)>>1;
            int y=query(l,r+mid);
            if(y>i)rt=mid,x=y;
            else lt=mid;
        }
        if(rt!=n-r){
            ans[r+rt]=i;
            pos[i]=r+rt;
            r=r+rt;
            i=x;
        }
    }
    vector<int> a,b;
    for(int i=0;i<n;i++){
        if(pos[i]==-1){
            b.push_back(i);
        }else{
            a.push_back(i);
        }
    }
    int tot=0;
    for(int i=1;i<a.size();i++){
        int x=pos[a[i]];
        while(x<L){
            L--;
            if(ans[L]==-1)ans[L]=b[tot++];
        }while(x>R){
            R++;
            if(ans[R]==-1)ans[R]=b[tot++];
        }
    }
    return ans;
}

/*
cute zrr
i am zrr
*/
