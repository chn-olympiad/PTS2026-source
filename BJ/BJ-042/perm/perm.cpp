#include "perm.h"

int C, T;

void init(int c, int t)
{
    C = c, T = t;
    return;
}

std::vector<int> perm(int n)
{
    std::vector<int> ans(n);
    for(int i = 0; i <= n - 1; i++)
        ans[i] = -1;
    int res = 0, lm = 0, rm = n - 1;
    for(int i = 0; i <= n - 1; i++)
    {
        int pos = n, id = n, l, r;
        if(i == 0) l = 0, r = n - 1;
        else l = rm + 1, r = n - 1;
        //std::cout << lm << " " << rm << std::endl;
        while((l <= r && l > rm) || (l <= r && i == 0))
        {
            int mid = (l + r) / 2;
            res = query(lm, mid);
            //std::cout << lm << " " << mid << " " << res << std::endl;
            if(res >= i + 1) r = mid - 1, pos = mid, id = res;
            else l = mid + 1;
        }
        if(pos < n)
        {
            rm = std::max(rm, pos);
            if(i == 0)
            {
                lm = pos, rm = pos;
                ans[pos] = 0;
                continue;
            }
            if(id == i + 1) ans[pos] = i;
            else
            {
                for(int j = pos; i <= id - 1; i++)
                {
                    while(ans[j] != -1)
                    {
                        j--;
                    }
                    ans[j] = i;
                }
                i = id - 1;
            }
            continue;
        }
        pos = -1, id = -1;
        if(i == 0) l = 0, r = n - 1;
        else l = 0, r = lm - 1;
        while((l <= r && r < lm) || (l <= r && i == 0))
        {
            int mid = (l + r) / 2;
            res = query(mid, rm);
            //std::cout << mid << " " << rm << " " << res << std::endl;
            if(res >= i + 1) l = mid + 1, pos = mid, id = res;
            else r = mid - 1;
        }
        if(pos >= 0)
        {
            lm = std::min(lm, pos);
            if(i == 0)
            {
                lm = pos, rm = pos;
                ans[pos] = 0;
                continue;
            }
            if(id == i + 1) ans[pos] = i;
            else
            {
                for(int j = pos; i <= id - 1; i++)
                {
                    while(ans[j] != -1)
                    {
                        j++;
                    }
                    ans[j] = i;
                }
                i = id - 1;
            }
            continue;
        }
    }
    /*
    for(int i = 0; i <= n - 1; i++)
        std::cout << ans[i] << " ";
    std::cout << std::endl;
    */
    return ans;
}
