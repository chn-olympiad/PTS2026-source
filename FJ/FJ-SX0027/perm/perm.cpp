#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int wz0,cx1[33333],cx2[33333],ans[33333],qd[33333];
void init(int c,int t)
{

}
vector<int> perm(int n)
{
    for(int i=n-2;i>=0;i--)
    {
        cx1[i]=query(0,i);
        if(cx1[i]==0)
        {
            wz0=i+1;
            break;
        }
    }
    for(int i=wz0;i>=1;i--)
    {
        cx2[i]=query(i,n-1);
    }
    for(int i=0;i<=n-1;i++)
    {
        ans[i]=-1;
        qd[i]=-1;
    }
    ans[wz0]=0;
    qd[0]=wz0;
    for(int i=wz0+1;i<=n-1;i++)
    {
        if(cx1[i]!=cx1[i-1])
        {
            ans[i]=cx1[i-1];
            qd[cx1[i-1]]=i;
        }
    }
    for(int i=wz0-1;i>=0;i--)
    {
        if(cx2[i]!=cx2[i+1])
        {
            ans[i]=cx2[i+1];
            qd[cx2[i+1]]=i;
        }
    }
    int l=wz0,r=wz0;
    queue<int>q;
    for(int i=1;i<=n-1;i++)
    {
        if(qd[i]!=-1)
        {
            while(l>qd[i])
            {
                l--;
                if(ans[l]==-1)
                {
                    q.push(l);
                }
            }
            while(r<qd[i])
            {
                r++;
                if(ans[r]==-1)
                {
                    q.push(r);
                }
            }
        }
        else
        {
            ans[q.front()]=i;
            q.pop();
        }
    }
    vector<int>v;
    for(int i=0;i<=n-1;i++)
    {
        v.push_back(ans[i]);
    }
    return v;
}