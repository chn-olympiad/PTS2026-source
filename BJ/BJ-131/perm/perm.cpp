#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
const int maxn=30005;
vector<int>p;
void init(int c,int t)
{
    return ;
}
vector<int> perm(int n)
{
    p.clear();
    for(int i=1;i<=n;i++)
        p.push_back(0);
    int l=0,r=n-1;
    while(l<r)
    {
        int mid=(l+r)/2;
        if(query(0,mid)>0) r=mid;
        else l=mid+1;
    }
    int zero=l,now=1;
    r=l;
    while(1)
        {
            //cout<<"ppp"<<l<<" "<<r<<"\n";
            if(l==0 && r>=n-1) break;
            if(l==0)
            {
                //cout<<"???1\n";
                while(1)
                {
                    ++r;
                    int q=query(l,r);//cout<<"awa\n";
                    if(q>now)
                    {
                        //cout<<now<<" "<<q<<" "<<l<<" "<<r<<"\n";
                        int tot=r;
                        for(int i=now;i<q;i++)
                        {
                            while(p[tot] || tot==zero) tot--;
                            p[tot]=i;
                            //cout<<"add"<<r-(i-now)<<" "<<i<<"\n";
                        }
                        now=q;
                        break;
                    }
                    //cout<<"???"<<now<<" "<<q<<"\n";
                }
                continue;
            }
            else if(r==n-1)
            {
                //cout<<"???2\n";
                while(1)
                {
                    --l;
                    int q=query(l,r);
                    if(q>now)
                    {
                        //cout<<now<<" "<<q<<" "<<l<<" "<<r<<"\n";
                        int tot=l;
                        for(int i=now;i<q;i++)
                        {
                            while(p[tot] || tot==zero) tot++;
                            p[tot]=i;
                            //cout<<"add"<<r-(i-now)<<" "<<i<<"\n";
                        }
                        now=q;
                        break;
                    }
                }
                continue;
            }
            int o=query(l,n-1);//cout<<"qwq\n";
            if(o>now)
            {
                //cout<<"???3\n";
                while(1)
                {
                    ++r;
                    int q=query(l,r);//cout<<"awa\n";
                    if(q>now)
                    {
                        //cout<<now<<" "<<q<<" "<<l<<" "<<r<<"\n";
                        int tot=r;
                        for(int i=now;i<q;i++)
                        {
                            while(p[tot] || tot==zero) tot--;
                            p[tot]=i;
                            //cout<<"add"<<r-(i-now)<<" "<<i<<"\n";
                        }
                        now=q;
                        break;
                    }
                    //cout<<"???"<<now<<" "<<q<<"\n";
                }
            }
            else
            {
                //cout<<"???4\n";
                while(1)
                {
                    --l;
                    int q=query(l,r);
                    if(q>now)
                    {
                        //cout<<now<<" "<<q<<" "<<l<<" "<<r<<"\n";
                        int tot=l;
                        for(int i=now;i<q;i++)
                        {
                            while(p[tot] || tot==zero) tot++;
                            p[tot]=i;
                            //cout<<"add"<<r-(i-now)<<" "<<i<<"\n";
                        }
                        now=q;
                        break;
                    }
                }
            }
        }
        int tot=0;
        for(int i=now;i<n;i++)
        {
            while(p[tot]) tot++;
            p[tot]=i;
        }
    //for(int i=0;i<n;i++)
    //    cout<<p[i]<<" ";
    return p;
}
