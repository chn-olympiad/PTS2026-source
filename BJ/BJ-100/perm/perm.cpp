#include "perm.h"
const int N=3e4+10;
void init(int c, int t)
{
    return;
}
int a[N],val[N],book[N];
std::vector<int>perm(int n)
{
    for(int i=0;i<n;i++)a[i]=-1,val[i]=book[i]=0;
    int l=0,r=n-1,k=0;
    a[l]=val[l]=query(l+1,r);
    a[r]=val[r]=query(l,r-1);
    book[a[l]]=book[a[r]]=1;
    k=n-1;
    while(l+1<r)
    {
        if(val[l]<val[r])
        {
            r--;
            val[r]=query(l,r-1);
            if(val[r]<val[r+1])a[r]=val[r];
            else
            {
                while(book[k])k--;
                a[r]=k;
            }
            book[a[r]]=1;
        }
        else
        {
            l++;
            val[l]=query(l+1,r);
            if(val[l]<val[l-1])a[l]=val[l];
            else
            {
                while(book[k])k--;
                a[l]=k;
            }
            book[a[l]]=1;
        }
    }
    std::vector<int>ans;
    for(int i=0;i<n;i++)ans.push_back(a[i]);
    return ans;
}