#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=60005;
int id;
void init(int c, int t) {
    id=c;
    return;
}
int liml[N],limr[N],used[N],anti[N];
vector<int> sol2n(int n){
    vector<int> ans(n,-1);

    int L=0,R=n-1;
    while(L<R) {
        int mid=L+R>>1,now=query(0,mid);
        if(now==0) L=mid+1;
        else R=mid;
    }

    // printf("pos0=%d\n",L);
    ans[L]=0; used[0]=1;
    for(int i=1;i<n;){
        int flag=(L==0); 
        if(!flag) {
            int now=query(0,R);
            if(now<=i) flag=1; 
        }
        //0=left 1=right

        if(flag) while(R!=n-1) {
            R++;
            int now=query(L,R);
            if(now>i) {
                ans[R]=i; used[i]=1;
                for(int j=i+1;j<now;++j) liml[j]=L,limr[j]=R;
                i=now;
                break;
            }
        }
        else while(L!=0) {
            L--;
            int now=query(L,R);
            if(now>i) {
                ans[L]=i; used[i]=1;
                for(int j=i+1;j<now;++j) liml[j]=L,limr[j]=R;
                i=now;
                break;
            }
        }
        // printf("L=%d R=%d now=%d\n",L,R,i);
    }
    set<int> s;
    for(int i=0;i<n;++i) if(ans[i]==-1) s.insert(i);
    for(int i=0;i<n;++i) {
        if(used[i]) continue;
        
        int pos=(*s.lower_bound(liml[i])); 
        s.erase(pos); ans[pos]=i;

        // printf("i=%d [%d,%d]\n",i,liml[i],limr[i]);
        // assert(liml[i]!=0);
        // assert(pos<=limr[i]);
    }
    for(int i=0;i<n;++i) liml[i]=limr[i]=used[i]=0;

    return ans;
}
std::vector<int> perm(int n) {
    vector<int> ans(n,-1);

    int pos=0,lst=n+1;
    for(int i=n-2;i>=0;--i) {
        int now=query(0,i);
        if(now!=lst) {
            lst=now; ans[i+1]=now; used[now]=1;
            anti[now]=i+1;
        } 
        if(now==0) {
            pos=i+1; break;
        }
    }
    lst=n+1;
    for(int i=1;i<=pos;++i) {
        int now=query(i,n-1);
        if(now!=lst) {
            lst=now; ans[i-1]=now; used[now]=1;
            anti[now]=i-1;
        }
    }
    // printf("pos=%d\n",pos);
    // for(int i=0;i<n;++i) printf("ans[%d]=%d\n",i,ans[i]);

    set<int> s;
    int L=pos,R=pos;
    for(int i=0;i<n;++i) if(ans[i]==-1) s.insert(i);
    for(int i=0;i<n;++i) {
        if(used[i]) L=min(L,anti[i]),R=max(R,anti[i]);
        else {
            int pos=(*s.lower_bound(L)); 
            s.erase(pos); ans[pos]=i;
        }
    }
    for(int i=0;i<n;++i) liml[i]=limr[i]=used[i]=anti[i]=0;

    return ans;
}
