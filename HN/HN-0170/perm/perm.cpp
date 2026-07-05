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
    int l = 0,r = n - 1,opt = 0;
    while(l < r)
    {
        int mid = (l + r) >> 1;
        int p = query(l,mid);
        if(p > 0)r = mid;
        else l = mid + 1;
    }
    ve[0] = l,seat[l] = 0;
    int tru = 1;
    for(int i = 1;i < n;i ++)
    {
        int L = l,R = r,ans = i;
        if(l == 0 || query(L,n - 1) > i)
            while(R + 1 < n && ans == i)ans = query(L,++R),attend.push(R);
        else
        {
            while(L - 1 >= 0 && ans == i)ans = query(--L,R),attend.push(L);
        }
        if(l != L)ve[i] = L,seat[L] = i;
        else ve[i] = R,seat[R] = i;
        l = L,r = R;
        if(ans > i)
        {
            for(int j = i + 1;j < ans;j ++)
                if(!ve[j] && seat[ve[j]] != j)
                {
                    if(attend.empty())return seat;
                    while(seat[attend.top()] > 0 || ve[0] == attend.top())attend.pop();
                    seat[attend.top()] = j,ve[j] = attend.top();
                }
            i = ans - 1;
        }
    }
    int ds = 0;
    for(int i = 0;i < n;i ++)
        if(!ve[i] && seat[ve[i]] != i)
        {
            while(ds + 1 < n && (seat[ds] || ve[0] == ds))ds ++;
            ve[i] = ds,seat[ds] = i;
        }
    return seat;
}/*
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
    int l = 0,r = n - 1,opt = 0,wss = n,pdd = n - 1,flag = 0;
    for(int i = 1;i <= n;i ++)
    {
        if(!flag)r --;
        else l ++;
        if(r < l)
        {
            seat[r + 1] = 0,ve[0] = r + 1;
            break ;
        }
        int w = query(l,r);
        if(w == 0)
        {
            if(flag == 1)break ;
            seat[r + 1] = 0,ve[0] = r + 1,r ++,flag ++;
            r = n - 1;
        }
        else
        {
            if(w != wss)
            {
                if(!flag)seat[r + 1] = w,ve[w] = r + 1;
                else seat[l - 1] = w,ve[w] = l - 1;
            }
            else
            {
                for(int j = pdd;j >= 0;j --)
                    if(!ve[j])
                    {
                        if(!flag)seat[r + 1] = j,ve[j] = r + 1;
                        else seat[l - 1] = j,ve[j] = l - 1;
                        break ;
                    }
            }
        }
        wss = w;
    }
    return seat;
}
*/
