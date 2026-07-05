#include "perm.h"
#include<bits/stdc++.h>
int o;
void init(int c, int t) {
    o=c;
    return;
}
std::vector<int> ans;
int h[30005],ml[30005],mr[30005];
std::map<std::pair<int,int>,int> mp;
int cv(int l,int r)
{
    if(mp.count({l,r})!=0) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
std::vector<int> perm(int n) {
    int i,j,k,l,r,x,y,s=0,now,la,L,R,lc,rc;
    ans.clear();
    mp.clear();
    for(i=0;i<n;i++) ans.push_back(-1),h[i]=0,ml[i]=mr[i]=0;
    la=0;
    for(i=0;i<n;i+=sqrt(n))
    {
        now=cv(0,i);
        L=R=i;
        if(now!=0)
        {
            break;
        }
        la=i;
    }
    j=i;
    for(i=la;i<=j;i++)
    {
        now=cv(0,i);
        if(now!=0)
        {
            h[0]=1;
            ans[i]=0;
            L=R=i;
            break;
        }
    }  
    for(i=1;i<n;)
    {
        lc=cv(L,n-1);
        // std::cerr<<i<<std::endl;
        if(lc==i)
        {
            int la=L;
            while(1)
            {
                L-=sqrt(n);
                L=std::max(L,0);
                lc=cv(L,R);
                if(lc>i)
                {
                    break;
                }
                la=L;
            }
            j=L;
            for(L=la;L>=j;L--)
            {
                lc=cv(L,R);
                if(lc>i) break;
            }
            // std::cerr<<L<<" "<<R<<" "<<lc<<"?\n";
            ans[L]=i;
            h[i]=1;
            now=i+1;
            for(j=L;j<=R&&now<lc;j++) if(ans[j]==-1) ans[j]=now,now++;
            i=lc;
            // std::cerr<<L<<" "<<R<<" "<<lc<<"\n";
            continue;
        }
        else if(L!=0||R!=n-1)
        {
            int la=R;
            while(1)
            {
                R+=sqrt(n);
                R=std::min(R,n-1);
                rc=cv(L,R);
                if(rc>i)
                {
                    break;
                }
                la=R;
            }
            j=R;
            for(R=la;R<=j;R++)
            {
                rc=cv(L,R);
                if(rc>i) break;
            }
            ans[R]=i;
            h[i]=1;
            now=i+1;
            for(j=L;j<=R&&now<rc;j++) if(ans[j]==-1) ans[j]=now,now++;
            i=rc;
            // std::cerr<<L<<" "<<R<<" "<<rc<<" "<<cv(L,R)<<"\n";
            continue;
        }
        // std::cerr<<L<<" "<<R<<"?\n";
        // k=i;
        // i=cv(L,R);
        now=i+1;
        for(j=L;j<=R;j++) if(ans[j]==-1) ans[j]=now,now++;
        break;
    }
    return ans;
}
