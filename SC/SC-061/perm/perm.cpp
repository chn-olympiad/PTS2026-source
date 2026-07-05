#include "perm.h"
#include <vector>
#include <queue>
#include <set>
using namespace std;

void init(int c, int t)
{return;}
vector<int> perm(int n)
{
    vector<int> ans(n,-1);
    priority_queue<int,vector<int>,greater<int> > q;
    set<int> ind;
    for(int i = 1;i < n;i++)
        q.emplace(i);
    for(int i = 0;i < n;i++)
        ind.emplace_hint(ind.end(),i);
    int l = 0,r = n - 1,mid,ret,nxt,pos,L,R;
    while(l <= r)
    {
        mid = (l + r) >> 1;
        if(query(0,mid))
            pos = mid,r = mid - 1;
        else
            l = mid + 1;
    }
    ans[pos] = 0,L = pos,R = pos;
    ind.erase(pos);
    for(int i = 1;i < n;)
    {
        if(query(0,R) > i)
        {
            l = 0,r = L - 1;
            while(l <= r)
            {
                mid = (l + r) >> 1;
                if((ret = query(mid,R)) > i)
                    nxt = ret,pos = mid,l = mid + 1;
                else
                    r = mid - 1;
            }
        }
        else
        {
            l = R + 1,r = n - 1;
            while(l <= r)
            {
                mid = (l + r) >> 1;
                if((ret = query(L,mid)) > i)
                    nxt = ret,pos = mid,r = mid - 1;
                else
                    l = mid + 1;
            }
        }
        ans[pos] = i,L = min(L,pos),R = max(R,pos);
        ind.erase(pos),q.pop();
        for(auto it = ind.lower_bound(L);*it <= R;)
        {
            if(q.empty() || q.top() >= nxt)
                break;
            ans[*it] = q.top(),q.pop();
            it = ind.erase(it);
        }
        i = nxt;
    }
    return ans;
}