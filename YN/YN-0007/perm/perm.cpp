#include "perm.h"
#include <algorithm>
#include <vector>
//实际上，我们只关心某一数字所在的区间
//该区间包含了所有小于该数字的数

void init(int c,int t)
{
    return;
}

std::vector<int> perm(int n)
{
    std::vector<int> ans(n);
    std::vector<int> used(n);
    std::vector<std::pair<int,int>> f;
    int temp,minn=n,k=-1;
    //k记录0的位置

    //样例提供了一种好的思路
    //从少一个作和少一个右开始
    //直到遇到0，然后从另一个方向开始
    //可以确定所有关键数字（改动后答案错误）
    //然后从大到小填写不关键数字
    //通过这种方案，可以 AC

    //先从左边开始，直到遇到0
    for (int i=1;i<n;i++)
    {
        temp=query(i,n-1);
        if (temp<minn)
        {
            minn=temp;
            ans[i-1]=temp;
            used[temp]=1;
            if (temp==0)
            {
                k=i-1;
                break;
            }
        }
        else
        {
            f.push_back(std::make_pair(-temp,i-1));
        }
    }
    if (k==-1)
    {
        k=n-1;
        ans[n-1]=0;
        used[0]=1;
    }
    //然后从右边开始
    minn=n;
    for (int i=n-2;i>=k;i--)
    {
        temp=query(0,i);
        if (temp<minn)
        {
            minn=temp;
            ans[i+1]=temp;
            used[temp]=1;
            if (temp==0)
            {
                k=i-1;
                break;
            }
        }
        else
        {
            f.push_back(std::make_pair(-temp,i+1));
        }
    }
    //最后填入不重要数字
    sort(f.begin(),f.end());
    int p=n-1;
    for (auto node:f)
    {
        while (used[p]==1)
        {
            p--;
            if (p<0)
            {
                break;
            }
        }
        ans[node.second]=p;
        used[p]=1;
    }
    return ans;
}
