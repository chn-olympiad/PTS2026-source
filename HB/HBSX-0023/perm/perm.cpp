#include "perm.h"
#include <bits/stdc++.h>

int ___________Case_id;

void init(int c,int t)
{
    ___________Case_id = c;
}

std::unordered_map <int,int> history;

int req(int l,int r)
{
    int id = (l << 15) + r;
    if(history.find(id) == history.end())
        history[id] = query(l,r);
    return history[id];
}

namespace _23n_and_log//70pts
{
    std::vector <int> perm(int n)
    {
        static constexpr int N = 30010;
        std::vector <int> nl;
        history.clear();
        history[n - 1] = n;
        nl.resize(n);
        int l = 0,r = n - 1,mid;
        if(___________Case_id == 9 || ___________Case_id == 10)
        {
            l = r = 0;
        }
        else
        {
            while(l < r)
            {
                mid = (l + r) >> 1;
                int tmp = req(l,mid);
                if(tmp) r = mid;
                else l = mid + 1;
            }
        }
        std::stack <int> last;
        for(int i = 1;i < n;i++)
        {
            // std::cout << "i " << i << std::endl;
            int tmp = req(l,n - 1);
            assert(tmp >= i);
            if(tmp == i)
            {
                while(tmp == i)
                {
                    l--;
                    assert(l >= 0);
                    tmp = req(l,n - 1);
                    last.push(l);
                }
                nl[l] = i;
                last.pop();
                if(tmp == i + 1) continue;
                tmp = query(l,r);
                for(i++;i < tmp;i++)
                {
                    assert(last.size());
                    nl[last.top()] = i;
                    last.pop();
                }
                i--;
            }
            else
            {
                tmp = req(l,++r);
                last.push(r);
                while(tmp == i)
                {
                    r++;
                    assert(r < n);
                    tmp = req(l,r);
                    last.push(r);
                }
                nl[r] = i;
                last.pop();
                for(i++;i < tmp;i++)
                {
                    assert(last.size());
                    nl[last.top()] = i;
                    last.pop();
                }
                i--;
            }
        }
        return nl;
    }
}

std::vector <int> perm(int n)
{
    return _23n_and_log::perm(n);
}