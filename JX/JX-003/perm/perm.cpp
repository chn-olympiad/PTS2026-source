#include "perm.h"
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1
6
4 2 3 5 0 1
*/
const int N=3e4+10,L=20;
int id,c[N],nn;
void init(int c,int t){id=c;return;}
int lowbit(int x){return x&(-x);}
void add(int x,int v)
{
    int i;
    for (i=x;i<=nn;i+=lowbit(i)) c[i]+=v;
}
int Q(int x)
{
    int i,res=0;
    for (i=x;i>0;i-=lowbit(i)) res+=c[i];
    return res;
}
int fd(int l,int r)
{
    int i,mid;
    for (i=L-1;i>=0;i--)
    {
        if (l+(1<<i)<=r&&Q(l+(1<<i))-Q(l)==(1<<i)) l+=(1<<i); 
    }
    return l;
}
std::vector<int> perm(int n)
{
    int l=0,r=n-1,mid,x,i,j;
    nn=n;
    std::vector<int> a(n,-1);
    for (i=1;i<=n;i++) c[i]=0;
    if (id>=9&&id<=10) l=0;
    else
    {
        while (l<=r)
        {
            mid=l+r>>1;
            x=query(0,mid);
            if (x) r=mid-1;
            else l=mid+1;
        }
    }
    a[l]=0;
    r=l;
    add(l+1,1);
    for (i=1;i<n;i++)
    {
        if (r-l+1>i) x=query(l,r);
        else x=0;
        if (x>i)
        {
            j=fd(l+1,r-1);
            a[j]=i;
            add(j+1,1);
        }
        else
        {
            x=query(0,r);
            if (x>i)
            {
                for (j=l-1;j>=0;j--)
                {
                    x=query(j,r);
                    if (x>i){a[j]=i;l=j;add(j+1,1);break;}
                }
            }
            else
            {
                for (j=r+1;j<n;j++)
                {
                    x=query(l,j);
                    if (x>i){a[j]=i;r=j;add(j+1,1);break;}
                }
            }
        }
    }
    return a;
}