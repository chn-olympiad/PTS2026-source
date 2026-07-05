//huang liang yi meng jie cheng hui~~~~
//My dream has been broken!
//
#include "perm.h"
#include<bits/stdc++.h>
#define N 30010
using namespace std;

void init(int c, int t) {


    return;
}
std::vector<int> perm(int n) {
    //query(0, 3);
    //query(3, 4);
    //query(1, 5);
    //query(3, 5);
    int a[N],key[N],tag[N];

    for(int i=0;i<=n;i++)
    {

        key[i]=-1;
        tag[i]=0;
    }
    int pos0=0,tmp=query(0,0);
    if(tmp==1) pos0=0;
    else
    {
        int l=0,r=n-1;
        while(l<r)
        {
            int mid=(l+r)>>1;
            if(query(0,mid)==0) l=mid+1;
            else r=mid;
        }
        pos0=r-1;
    }

    key[0]=pos0;
    tag[pos0]=1;

    tmp = query(pos0,n-1);
    for(int i=pos0-1;i>=0;i--)
    {
        int t2=query(i,n-1);
        if(tmp!=t2)
        {

            key[tmp]=i;
            tmp=t2;
        }

    }

    tmp = query(0,pos0);
    for(int i=pos0+1;i<=n-1;i++)
    {
        int t2=query(0,i);
        if(tmp!=t2)
        {

            key[tmp]=i;
            tag[i]=1;
            tmp=t2;
        }
    }
    queue<int>q;
    int res[N];
    vector<int>aha;
    aha.clear();
    for(int i=0;i<=n;i++) res[i]=-1;
    while(!q.empty()) q.pop();


    int ll = INT_MAX,rr=INT_MIN;
    for(int i=0;i<=n-1;i++)
    {
        if(key[i]==-1)
        {
            int kkk=q.front();
            q.pop();
            res[kkk]=i;
        }
        else
        {
            res[key[i]]=i;
            if(key[i]<ll)
            {
                for(int j=key[i];j<=ll;j++)
                {

                    if(!tag[j]&&res[j]==-1) q.push(j);
                }
                ll=key[i];
            }
            if(rr<key[i])
            {

                for(int j=rr;j<=key[i];j++)
                {

                    if(!tag[j]&&res[j]==-1) q.push(j);
                }
            }
        }
        aha.push_back(res[i]);
    }

    return aha;
}
