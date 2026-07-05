#include "perm.h"
#include <cstdio>
#include <cstdlib>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#define FOR(i,a,b) for(int i = (a);i <= (b);++i)
#define REP(i,a,b) for(int i = (a);i >= (b);--i)
#define ve std::vector
#define pb push_back
static int C,T;
void init(int c, int t) {
    C = c,T = t;
    return;
}
const int N = 3e4+10;
static int f[N],g[N];
static int totf,totg;
inline int findf(int x){
    // ++totf;
    return x==f[x]?x:f[x]=findf(f[x]);
}
inline int findg(int x){
    // ++totg;
    return x==g[x]?x:g[x]=findg(g[x]);
}
inline void mergef(int x,int y){
    if(x<0)return;
    // printf("fpre:x:%d y:%d\n",x,y);
    if((x=findf(x))==(y=findf(y)))return;
    // printf("fnow:x:%d y:%d\n",x,y);
    f[y] = x;
}
inline void mergeg(int x,int y){
    if(x<0)return;
    // printf("gpre:x:%d y:%d\n",x,y);
    if((x=findg(x))==(y=findg(y)))return;
    // printf("gnow:x:%d y:%d\n",x,y);
    g[y] = x;
}
std::vector<int> perm(int n){
    ve<int> ans(n);
    int vis[N];
    // printf("n:%d T:%d\n",n,T);
    FOR(i,0,n-1)vis[i] = 0;FOR(i,0,n-1)ans[i] = -1;
    FOR(i,0,n)f[i] = g[i] = i;
    if(n==1){
        ans[0] = 0;
        return ans;
    }
    if(C>=9&&C<=10){
        ans[0] = 0;
        int i = 0,g,now = 1,tmp;
        g = query(i,n-1);
        mergef(1,0);
        mergeg(-1,0);
        while(now!=g){
            // pre = i;
            for(;(tmp=query(0,i+1))==now;++i);
            //locate [pre,i+1] now-(tmp-1)
            // printf("now:%d tmp:%d i:%d j:%d\n",now,tmp,i,j);
            // exit(0);
            for(int k = findg(i+1);k>=0&&now!=tmp;k = findg(k-1)){
                vis[ans[k]=now++] = 1;
                mergef(k+1,k),mergeg(k-1,k);
            }
            now = tmp;
            // if(now!=tmp)printf("now:%d tmp:%d\n",now,tmp),exit(0);
            ++i;
        } 
    }
    else if(C>=11&&C<=12){
        // int ct = 0;
        //get pos
        int dl = 0,dr = n-1,mid,pos = -1;
        while(dl<=dr){
            mid = (dl+dr)>>1;
            if(query(dl,mid)!=0)pos = mid,dr = mid-1;
            else dl = mid+1;
        }
        if(pos==-1)puts("Err"),exit(0);
        // printf("pos:%d\n",pos);
        vis[ans[pos]=0] = 1;
        mergef(pos+1,pos);
        mergeg(pos-1,pos);
        //tow points
        int j = pos,i = pos,g,now;
        now = 1;
        bool ok0,ok1;ok0 = ok1 = 0;
        if(j!=0){
            if(query(0,i)>1)ok0 = 1;
            else ok1 = 1;
        }
        else ok1 = 1;
        // printf("%d %d\n",ok0,ok1);
        while(ok0||ok1){
            if(ok0){
                g = query(0,i);
                if(now==g)break;
                int pre = j;
                j-=g-now;
                REP(k,pre-1,j)vis[ans[k]=now++] = 1;
                if(now!=g)puts("Err"),exit(0);
                ok0 = 0;
                ok1 = i!=n-1;
            }
            else{
                // ok1 = ok0 = 0;
                g = query(j,n-1);
                if(now==g)break;
                // ++ct;
                // printf("ct:%d\n",ct);
                // printf("1:g:%d\n",g);
                int pre = i;
                i+=g-now;
                FOR(k,pre+1,i)vis[ans[k]=now++] = 1;
                if(now!=g)puts("Err"),exit(0);
                // printf("yes");
                // break;
                ok1 = 0;
                ok0 = j!=0;
            }
        }
    }
    else{
        // int ct = 0;
        //get pos
        int dl = 0,dr = n-1,mid,pos = -1;
        while(dl<=dr){
            mid = (dl+dr)>>1;
            if(query(dl,mid)!=0)pos = mid,dr = mid-1;
            else dl = mid+1;
        }
        if(pos==-1)puts("Err"),exit(0);
        // printf("pos:%d\n",pos);
        vis[ans[pos]=0] = 1;
        mergef(pos+1,pos);
        mergeg(pos-1,pos);
        //tow points
        int j = pos,i = pos,g,now;
        now = 1;
        bool ok0,ok1;ok0 = ok1 = 0;
        if(j!=0){
            if(query(0,i)>1)ok0 = 1;
            else ok1 = 1;
        }
        else ok1 = 1;
        // printf("%d %d\n",ok0,ok1);
        while(ok0||ok1){
            if(ok0){
                g = query(0,i);
                // ++ct;
                int tmp;
                // printf("0,g:%d\n",g);
                while(now!=g){
                    for(;now!=g&&(tmp=query(j-1,i))==now;--j);
                    //locate [j-1,pre] now-(tmp-1)
                    // printf("now:%d tmp:%d j:%d i:%d\n",now,tmp,j,i);
                    for(int k = findf(j-1);k<=i&&now!=tmp;k = findf(k+1)){
                        vis[ans[k]=now++] = 1;
                        mergef(k+1,k),mergeg(k-1,k);
                    }
                    now = tmp;
                    // if(now!=tmp)printf("now:%d tmp:%d\n",now,tmp),exit(0);
                    --j;
                }
                ok0 = 0;
                ok1 = i!=n-1;
            }
            else{
                // ok1 = ok0 = 0;
                g = query(j,n-1);
                // ++ct;
                // printf("ct:%d\n",ct);
                // printf("1:g:%d\n",g);
                int tmp,pre;
                while(now!=g){
                    pre = i;
                    for(;(tmp=query(j,i+1))==now;++i);
                    //locate [pre,i+1] now-(tmp-1)
                    // printf("now:%d tmp:%d i:%d j:%d\n",now,tmp,i,j);
                    // exit(0);
                    for(int k = findg(i+1);k>=j&&now!=tmp;k = findg(k-1)){
                        vis[ans[k]=now++] = 1;
                        mergef(k+1,k),mergeg(k-1,k);
                    }
                    now = tmp;
                    // if(now!=tmp)printf("now:%d tmp:%d\n",now,tmp),exit(0);
                    ++i;
                } 
                // printf("yes");
                // break;
                ok1 = 0;
                ok0 = j!=0;
            }
        }
        // printf("ct:%d %d %d\n",ct,totf,totg);
    }
    //get p and ans
    // FOR(i,0,n-1)printf("%d ",p[i]);putchar(10);
    // FOR(i,0,n-1)printf("%d ",vis[i]);putchar(10);
    
    int tp = 0;
    FOR(i,0,n-1)if(ans[i]==-1){
        for(;vis[tp];++tp);
        if(tp>n-1)puts("tp_err"),exit(0);
        ans[i] = tp;
        vis[tp] = 1;
    }
    // ve<int> ans;
    // FOR(i,0,n-1)printf("%d ",ans[i]);putchar(10);
    // FOR(i,0,n-1)ans.pb(p[i]);
    return ans;
}
