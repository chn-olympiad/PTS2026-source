#include "perm.h"
void init(int c, int t) 
{
    return;
}
std::vector<int> perm(int n) 
{
    std::vector<int> ans;
    ans.resize(n);
    bool fl[30100];
    for(int i = 0; i <= n; i++) fl[i] = 0;
    int l = 0, r = 0;
    int ll = 0, rr = n-1;
    while(ll < rr)
    {
        int mid = ((ll+rr) >> 1);
        if(query(ll, mid) != 0) rr = mid;
        else ll = mid+1;
    } 
    l = r = ll;
    ans[l] = 0, fl[0] = 1;
    int lst = 1;
    while((l != 0) || (r != n-1))
    {
        int num = query(l, r);
        for(int i = l; i <= r; i++) 
        {
            
            if(ans[i] || (i == ll)) continue;
            while(fl[lst]) lst++;
            if(lst > num-1) break;
            ans[i] = lst, fl[lst] = 1;
            
        }
        if((r == n-1) || (query(0, r) != num))
        {   
            for(int i = l-1; i >= 0; i--)
            {
                if(num != query(i, r))
                {
                    l = i; ans[i] = num, fl[num] = 1;
                    break;
                }
            }
        }
        else
        {
            for(int i = r+1; i < n; i++)
            {
                if(num != query(l, i))
                {
                    r = i; ans[i] = num, fl[num] = 1;
                    break;  
                }
            }
        }
    }
    for(int i = 0; i < n; i++)
    {    
        while(fl[lst]) lst++;
        if((!ans[i]) && (i != ll)) ans[i] = lst, fl[lst] = 1;
    }
    return ans;
}
