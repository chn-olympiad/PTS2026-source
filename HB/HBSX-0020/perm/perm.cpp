//sto sto sto Eason_cyx orz orz orz
//sto sto sto tham orz orz orz
//sto sto sto BadOmenX orz orz orz
//sto sto sto kkksc03 orz orz orz
//sto sto sto chen_zhe orz orz orz
//sto sto sto noip orz orz orz
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc,tt,nowmex[55][55],ans[500005],noww,lst,nc,cntt;
bool isfind[500005];
vector<int> ret;
void init(int c,int t)
{
    cc=c;
    return;
}
bool check(int n)
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++) isfind[j]=0;
        noww=0;
        for(int j = i; j < n; j++)
        {
            isfind[ans[j]]=1;
            while(isfind[noww]) noww++;
            if(noww!=nowmex[i][j])
            {
                return 0;
            }
        }
    }
    return 1;
}
vector<int> perm(int n)
{
    ret.clear();
    for(int i = 0; i < n; i++) ans[i]=-1;
    if(cc==9||cc==10)
    {
        ans[0]=0;
        lst=1;
        nc=0;
        for(int i = 1; i < n; i++)
        {
            noww=query(0,i);
            if(noww!=lst)
            {
                ans[i]=lst;
                for(int j = lst+1; j < noww; j++)
                {
                    while(ans[nc]!=-1) nc++;
                    ans[nc]=j;
                }
            }
            lst=noww;
        }
        for(int i = 0; i < n; i++)
        {
            ret.push_back(ans[i]);
        }
    }
    else if(cc==11||cc==12)
    {
        int nl=0,nr=n-1,fans,mid;
        while(nl<=nr)
        {
            mid=(nl+nr)>>1;
            if(query(1,mid))
            {
                nl=mid+1;
                fans=mid;
            }
            else
            {
                nr=mid-1;
            }
        }
        nl=nr=fans;
        for(int i = 1; i <= n; i++)
        {
            if(nl!=0&&query(nl-1,i)==i)
            {
                nr++;
                ans[nr]=i;
            }
            else
            {
                nl--;
                ans[nl]=i;
            }
        }
        for(int i = 0; i < n; i++)
        {
            ret.push_back(ans[i]);
        }
    }
    else
    {
        for(int i = 0; i < n; i++)
        {
            for(int j = i; j < n; j++)
            {
                nowmex[i][j]=query(i,j);
            }
        }
        for(int i = 0; i < n; i++) ans[i]=i;
        do
        {
            if(check(n))
            {
                break;
            }
        } while(next_permutation(ans,ans+n));
        for(int i = 0; i < n; i++)
        {
            ret.push_back(ans[i]);
        }
    }
    return ret;
}