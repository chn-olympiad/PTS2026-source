#include "perm.h"
using namespace std;
void init(int c,int t)
{

}
vector<int>perm(int n)
{
    vector<int>ans(n+1);
    for(int i=0;i<n;i++)ans[i]=0;
    int now=1,l=1;
    for(int i=1;i<n;i++)
    {
        int m=query(0,i);
        if(m>now)
        {
            ans[i]=now;
            while(now<m&&now<n)
            {
                while(ans[l]!=0&&l<n-1)l++;
                ans[l]=now;
                l++,now++;
            }
        }
    }
    return ans;
}