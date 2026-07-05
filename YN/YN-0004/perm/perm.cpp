#include "perm.h"
#include <bits/stdc++.h>
#define pb push_back
using namespace std;
int C,T,as[15][15];
void init(int c, int t){
    C=c,T=t;
    return ;
}
bool check(vector<int>ck,int n){
    for(int i=0;i<n;i++){
        bool b[12];
        int mn=0;
        memset(b,0,sizeof(b));
        for(int j=i;j<n;j++){
            b[ck[j]]=1;
            while(b[mn])
                mn++;
            if(mn!=as[i][j])
                return 0;
        }
    }
    return 1;
}
std::vector<int> perm(int n){
    vector<int>ans;
    int lst;
    ans.resize(n);
    if(C==9 or C==10){
        ans[0]=0;
        lst=n;
        queue<int>q;
        for(int i=n-2;i>=0;i--){
            int res=query(0,i);
            if(res<lst){
                for(int j=res+1;j<lst;j++)
                    q.push(j);
                ans[i+1]=res;
                lst=res;
            }
            else{
                int now=q.front();
                q.pop();
                ans[i+1]=now;
            }
        }
        return ans;
    }
    if(C<=3){
        int c[15],cnt=0;;
        for(int i=0;i<n;i++)
            for(int j=i;j<n;j++)
                as[i][j]=query(i,j);
        ans[0]=as[1][n-1];
        ans[n-1]=as[0][n-2];
        for(int i=0;i<n;i++)
            if(i!=ans[0] and i!=ans[n-1])
                c[++cnt]=i;
        do{
            for(int i=1;i<=cnt;i++)
                ans[i]=c[i];
            if(check(ans,n))
                return ans;
        }while(next_permutation(c+1,c+cnt+1));
    }
    int l=0,r=n-1;
    while(l<r){
        int mid=(l+r)/2;
        int res=query(l,mid);
        if(res>0)
            r=mid;
        else
            l=mid+1;
    }
    ans[r]=0;
    bool b[30005];
    memset(b,0,sizeof(b));
    queue<int>lq,rq;
    lst=n;
    for(int i=1;i<=r;i++){
        int res=query(i,n-1);
        if(res<lst){
            ans[i-1]=res;
            lst=res;
            lq.push(res);
            b[res]=1;
        }
    }
    lst=n;
    for(int i=n-2;i>=r;i--){
        int res=query(0,i);
        if(res<lst){
            ans[i+1]=res;
            lst=res;
            rq.push(res);
            b[res]=1;
        }
    }
    int now=n-1,el=0,er=n-1;
    while(lq.size() or rq.size()){
        if(lq.empty() or (rq.size() and lq.front()<rq.front())){
            int x=rq.front();
            rq.pop();
            while(ans[er]!=x and el<=er){
                if(b[now]){
                    now--;
                    continue;
                }
                ans[er]=now;
                now--;
                er--;
            }
            er--;
        }
        else{
            int x=lq.front();
            lq.pop();
            while(ans[el]!=x and el<=er){
                if(b[now]){
                    now--;
                    continue;
                }
                ans[el]=now;
                now--;
                el++;
            }
            el++;
        }
    }
    while(el<=er){
        if(b[now]){
            now--;
            continue;
        }
        if(er==r){
            er--;
            continue;
        }
        ans[er]=now;
        now--;
        er--;
    }
    return ans;
}
