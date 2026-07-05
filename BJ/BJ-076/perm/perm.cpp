#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int maxn=30005;
vector<int> ans;
bool q[maxn];
int C,T;
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
std::vector<int> perm(int n) {
    int L,R;
    ans.clear();
    for(int i=1; i<=n; ++i)
        ans.push_back(maxn);
    memset(q,0,sizeof(q));

    int l0=0,r0=n-1,mid0;
    while(l0<r0)
    {
        mid0=(l0+r0)>>1;
        if(query(l0,mid0)==0)
        {
            l0=mid0+1;
        }
        else
        {
            r0=mid0;
        }
    }
    L=R=l0;
    ans[l0]=0;

    /*
    for(int i=0; i<n; ++i)
        if(query(i,i)!=0)
        {
            L=R=i;
            ans[i]=0;
        }
    */
    q[0]=1;
    int now=1;


    //int time=0;
    while(!(L==0 && R==n-1))
    {
        /*
        if(time>=n)
            return ans;
        ++time;
        */
        if(query(L,n-1)==now)
        {
            if(C>=15)
            {
                for(int i=L-1; i>=max(0,L-16); --i)
                {
                    if(query(i,n-1)!=now)
                    {
                        ans[i]=now;
                        L=i;
                        q[now]=1;
                        break;
                    }
                }
            }
            if(!q[now])
            {
                int l=0,r=L-1,mid;
                while(l<r)
                {
                    mid=(l+r+1)>>1;
                    if(query(mid,n-1)!=now)
                    {
                        l=mid;
                    }
                    else
                    {
                        r=mid-1;
                    }
                }
                ans[l]=now;
                L=l;
                q[now]=1;
            }

        }
        else
        {
            if(C>=15)
            {
                for(int i=R+1; i<=min(n-1,R+16); ++i)
                {
                    if(query(0,i)!=now)
                    {
                        ans[i]=now;
                        R=i;
                        q[now]=1;
                        break;
                    }
                }
            }
            if(!q[now])
            {
                int l=R+1,r=n-1,mid;
                while(l<r)
                {
                    mid=(l+r)>>1;
                    if(query(0,mid)!=now)
                    {
                        r=mid;
                    }
                    else
                    {
                        l=mid+1;
                    }
                }
                ans[l]=now;
                R=l;
                q[now]=1;
            }

        }
        /*
        if(L==R)
            break;
        */
        int neww=query(L,R);
        int tot=now+1;
        for(int i=L; i<=R; ++i)
        {
            if(ans[i]>=n)
            {
                if(tot>=neww)
                    break;
                ans[i]=tot;
                q[tot]=1;
                ++tot;

            }
        }
        now=neww;
        /*
        if(q[now])
        {
            printf("er2 now=%d l=%d r=%d\n",now,L,R);
        }
        */
    }
    //printf("2\n");
    /*
    int tot=0;
    for(int i=0; i<n; ++i)
    {
        if(ans[i]>=n)
        {
            while(q[tot])
            {
                ++tot;
                if(tot>=n)
                {
                    printf("er!\n");
                    return ans;
                }
            }
            ans[i]=tot;
            q[tot]=1;
        }
    }
    while(q[tot])
    {
        ++tot;
    }
    printf("tot=%d\n",tot);
    */
    /*
    for(int i=0; i<n; ++i)
        printf("%d ",ans[i]);
    printf("\n");
    */
    return ans;
    //return std::vector<int>{4, 2, 5, 3, 0, 1};
}

