#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int ql[30005],qr[30005];
int pos0;
int a[30005];
vector<int> an;
std::vector<int> perm(int n) {
    qr[1]=n;
    for(int i=1;i<=n;i++)
        a[i]=-1;
    pos0=n;
    for(int i=2;i<=n;i++)
    {
        qr[i]=query(i-1,n-1);
        if(qr[i]==0)
        {
            pos0=i-1;
            break;
        }
    }
    for(int i=pos0;i<n;i++)
    {
        ql[i]=query(0,i-1);
    }
    ql[n]=n;
    int l=pos0,r=pos0;
    int pl=pos0,pr=pos0;
    a[pos0]=0;
    for(int i=1;i<n;)
    {
        if(ql[r]<=i)
        {
            while(ql[r]<=i)
                r++;
            a[r]=i;
            for(int j=i+1;j<min(ql[r],qr[l]);j++)
            {
                while(a[pr]!=-1 && pr<r)
                    pr++;
                if(pr==r)
                    while(a[pl]!=-1)
                        pl--;
                if(pr!=r)
                    a[pr]=j;
                else
                    a[pl]=j;
            }
        }
        else
        {
            while(qr[l]<=i)
                l--;
            a[l]=i;
            for(int j=i+1;j<min(ql[r],qr[l]);j++)
            {
                while(a[pr]!=-1 && pr<r)
                    pr++;
                if(pr==r)
                    while(a[pl]!=-1)
                        pl--;
                if(pr!=r)
                    a[pr]=j;
                else
                    a[pl]=j;
            }
        }
        i=min(ql[r],qr[l]);
    }
    an.clear();
    for(int i=1;i<=n;i++)
        an.push_back(a[i]);
    return an;
}
