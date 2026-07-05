#include <iostream>
#include <algorithm>
#include <vector>
#include <stack>
#include "perm.h"
using namespace std;
void init(int c,int t)
{
    return ;
}
std::vector<int> perm(int n)
{
    vector<int>ve,seat;
    stack<int>attend;
    ve.clear(),seat.clear();
    while(!attend.empty())attend.pop();
    for(int i = 1;i <= n;i ++)ve.push_back(0),seat.push_back(0);
    int l = 0,r = n - 1,opt = 0,wss = n,pdd = n - 1;
    for(int i = 1;i <= n;i ++)
    {
        if(!flag)r --;
        else l ++;
        int w = query(l,r);
        if(w == 0)seat[r + 1] = 0,ve[0] = r + 1,flag = 1;
        else
        {
            if(w != wss)
            {
                if(flag)seat[r + 1] = w,ve[w] = r + 1;
                else seat[l - 1] = w,ve[w] = l - 1;
            }
            else
            {
                for(int j = pdd;j >= 0;j --)
                    if(!ve[j])
                    {
                        if(flag)seat[r + 1] = j,ve[j] = r + 1;
                        else seat[l - 1] = j,ve[j] = l - 1;
                        break ;
                    }
            }
        }
        wss = w;
    }
    return seat;
}
