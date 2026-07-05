#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cc,tt;
const int N=3e4+5;
bool ok[N],ok_pos[N];
int pos[N];
void init(int c, int t)
{
    cc=c;
    return;
}
std::vector<int> perm(int n)
{
    vector<int> a(n,0);
    //for(int i=0;i<n;i++)
    //    a[i]=i;
    //return a;
    memset(ok,0,sizeof(ok));
    if(cc!=11&&cc!=12)
    {
        memset(ok_pos,0,sizeof(ok_pos));
        a[0]=query(1,n-1);
        a[n-1]=query(0,n-2);
        ok[a[0]]=ok[a[n-1]]=1;
        pos[a[0]]=0;
        pos[a[n-1]]=n-1;
        ok_pos[0]=ok_pos[n-1]=1;
        if(a[0]+a[n-1]==1)
        {
            for(int i=1;i<=n-2;i++)
                a[i]=i+1;
            return a;
        }
    }
    int l=1,r=n-2,cnt=2;
    if(cc==11||cc==12) l=0,r=n-1;
    if(!ok[0])
    {
        while(l<=r)
        {
            int mid=(l+r)>>1;
            if(query(l,mid)) pos[0]=mid,r=mid-1;
            else l=mid+1;
        }
        ok_pos[pos[0]]=1;
        a[pos[0]]=0;
        ok[0]=1;
        cnt++;
    }
    if(cc==11||cc==12)
    {
        int k=pos[0];
        int ll=k,rr=k,now=1;
        //return a;
        while(now<n)
        {
            if((ll>0&&query(ll-1,rr)>now)||rr==n-1)
            {
                a[--ll]=now;
                now++;
            }
            else
            {
                a[++rr]=now;
                now++;
            }
        }
        return a;
    }
    //return a;
    int tmp,ll=pos[0],rr=pos[0],now=0;
    if(pos[0]==n-2&&pos[1]==0&&ok[1])
    {
        for(int i=1;i<=n-3;i++)
        {
            while(ok[now]) now++;
            a[i]=now;
            ok[now]=1;
        }
        return a;
    }
    if(pos[0]==1&&ok[1]&&pos[1]==n-1)
    {
        for(int i=2;i<=n-2;i++)
        {
            while(ok[now]) now++;
            a[i]=now;
            ok[now]=1;
        }
        return a;
    }
    //return a;
    int j=0;
    while(1)
    {
        //assert(j>1);
        j++;
        //if(j==2) return a;
        while(ok[now])
        {
            ll=min(ll,pos[now]);
            rr=max(rr,pos[now]);
            now++;
        }
        while(1)
        {
            tmp=query(ll,rr);
            if(tmp<=now) break;
            int nn=now,used=ll;
            while(now<tmp)
            {
                while(ok[now])
                {
                    ll=min(ll,pos[now]);
                    rr=max(rr,pos[now]);
                    now++;
                }
                if(now>=tmp) break;
                while(ok_pos[used]) used++;
                a[used]=now;
                pos[now]=used;
                ok[now]=ok_pos[used]=1;
                cnt++;
            }
        }
        if(ll<=1&&rr>=n-2)
        {
            for(int i=0;i<n;i++)
                if(!ok_pos[i])
                {
                    while(ok[now]) now++;
                    a[i]=now;
                    ok[now]=1;
                }
            return a;
        }
        l=1,r=n-2;
        if(query(0,rr)>now) r=ll-1;
        else l=rr+1;
        while(l<=r)
        {
            int mid=(l+r)>>1;
            if(query(min(ll,mid),max(rr,mid))>now)
            {
                pos[now]=mid;
                if(mid<=ll) l=mid+1;
                else r=mid-1;
            }
            else
            {
                if(mid<=ll) r=mid-1;
                else l=mid+1;
            }
        }
        ok_pos[pos[now]]=1;
        a[pos[now]]=now;
        ok[now]=1;
        cnt++;
        //a[0]=pos[now];
        ll=min(ll,pos[now]);
        rr=max(rr,pos[now]);
        if(ll<=1&&r>=n-2)
        {
            for(int i=0;i<n;i++)
                if(!ok_pos[i])
                {
                    while(ok[now]) now++;
                    a[i]=now;
                }
            return a;
        }
       // return a;
        while(1)
        {
            tmp=query(ll,rr);
            if(tmp<=now) break;
            int nn=now,used=ll;
            while(now<tmp)
            {
                while(ok[now])
                {
                    ll=min(ll,pos[now]);
                    rr=max(rr,pos[now]);
                    now++;
                }
                if(now>=tmp) break;
                while(ok_pos[used]) used++;
                a[used]=now;
                pos[now]=used;
                ok[now]=ok_pos[used]=1;
                cnt++;
            }
        }
        //a[0]=cnt;
        //return a;
        while(ok[now])
        {
            ll=min(ll,pos[now]);
            rr=max(rr,pos[now]);
            now++;
        }
        if(cnt==n)
            return a;
        if(cnt==n-1)
        {
            int upos,unum;
            for(int i=0;i<n;i++)
                if(!ok_pos[i])
                {
                    upos=i;
                    break;
                }
            for(int i=0;i<n;i++)
                if(!ok[i])
                {
                    unum=i;
                    break;
                }
            a[upos]=unum;
            return a;
        }
    }
    return a;
}
