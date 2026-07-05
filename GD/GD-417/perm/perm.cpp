#include<bits/stdc++.h>
#include "perm.h"
#define ll int
using namespace std;
ll cases,q;

void init(ll c,ll t)
{
    cases=c,q=t;
    return;
}

vector<ll> perm(ll n)
{
    
    ll lp[30005],rp[30005];
    memset(lp,0,sizeof lp);
    memset(rp,0,sizeof rp);

    ll L=0,R=n-1;

    // find 0
    while(L<R)
    {
        ll Mid=(L+R)>>1;
        ll k=query(0,Mid);
        if(k>0)R=Mid;
        else L=Mid+1;
    }

    lp[0]=rp[0]=L;
    //cout<<lp[0]<<'\n';
    ll prleft=L,prright=L;

    for(ll i=1;i<n;i++)
    {
        //cout<<"i = "<<i<<" , left = "<<prleft<<" , right = "<<prright<<" .\n";
        
        ll is_left=false;
        if(query(0,prright)>i)is_left=true;

        if(is_left)
        {
            L=0,R=prleft-1;
            while(L<R)
            {
                ll Mid=(L+R+1)>>1;
                ll k=query(Mid,prright);
                if(k>i)L=Mid;
                else R=Mid-1;
            }
            ll k=query(R,prright);
            lp[i]=rp[i]=R;
            for(ll j=i+1;j<k;j++)lp[j]=R+1,rp[j]=prright-1;
            prleft=R;
            i=k-1;
        }
        else
        {
            L=prright+1,R=n-1;
            while(L<R)
            {
                ll Mid=(L+R)>>1;
                ll k=query(prleft,Mid);
                if(k>i)R=Mid;
                else L=Mid+1;
            }
            ll k=query(prleft,L);
            lp[i]=rp[i]=L;
            for(ll j=i+1;j<k;j++)lp[j]=prleft+1,rp[j]=L-1;
            prright=L;
            i=k-1;
        }
        //cout<<"i = "<<i<<" , left = "<<prleft<<" , right = "<<prright<<" .\n";
    }

    vector<ll> ans(n,0);

    if(cases<=8)
    {
        for(ll i=1;i<n;i++)
        {
            //cout<<lp[i]<<' '<<rp[i]<<'\n';
            for(ll j=lp[i];j<=rp[i];j++)
            {
                if(ans[j]==0&&j!=lp[0]){ans[j]=i;break;}
            }
        }
    }
    else
    {
        vector<pair<pair<ll,ll>,ll>> fr;
        ll o=0;
        for(ll i=1;i<n;i++)
        {
            if(lp[i]==rp[i])ans[lp[i]]=i;
            else fr.push_back({{rp[i],lp[i]},i});
        }
        sort(fr.begin(),fr.end());
        //for(ll i=0;i<fr.size();i++)cout<<fr[i].first.first<<' '<<fr[i].first.second<<'\n';
        for(ll i=0;i<n;i++)
        {
            if(ans[i]==0&&i!=lp[0])
            {
                for(ll j=o;j<fr.size();j++)
                {
                    //cout<<i<<' '<<j<<'\n';
                    if(fr[j].first.second<=i&&fr[j].second!=-1)
                    {
                        ans[i]=fr[j].second;
                        fr[j]={{-1,-1},-1};
                        while(fr[o].second==-1&&o<fr.size()-1)o++;
                        break;
                    }
                }
            }
        }
        //for(ll i=0;i<n;i++)cout<<ans[i]<<' ';
    }

    return ans;
}