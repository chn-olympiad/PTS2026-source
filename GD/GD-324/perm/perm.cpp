#include "perm.h"
#include <map>
#include <utility>
#include <vector>
using namespace std;

map<pair<int, int>, int> cache;

void init(int c, int t)
{
}
inline int findZero(const int &n)
{
    int l = 0, r = n - 1, mid;
    while (l < r)
    {
        mid = (l + r) >> 1;
        if (query(l, mid))
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
inline void clear_cache()
{
    cache.clear();
}
inline int cached_query(const pair<int, int> &rng)
{
    auto it = cache.lower_bound(rng);
    if (it != cache.end() && it->first == rng)
        return it->second;
    return cache.emplace_hint(it, rng, query(rng.first, rng.second))->second;
}
vector<int> perm(int n)
{
    clear_cache();
    int l = findZero(n), r = l, curpos = 1, tmp;
    vector<int> ans(n), pos;
    while (curpos < n)
    {
        if (cached_query({l, n - 1}) > curpos)
        {
            for (int i = r + 1; i < n; ++i)
            {
                if ((tmp = cached_query({l, i})) > curpos)
                {
                    ans[i] = curpos++;
                    while (curpos < tmp && !pos.empty())
                        ans[pos.back()] = curpos++, pos.pop_back();
                    ++r;
                    while (curpos < tmp && r < i)
                        ans[r++] = curpos++;
                    while (r < i)
                        pos.emplace_back(r++);
                    break;
                }
            }
        }
        else
        {
            for (int i = l - 1; i >= 0; --i)
            {
                if ((tmp = cached_query({i, r})) > curpos)
                {
                    ans[i] = curpos++;
                    while (curpos < tmp && !pos.empty())
                        ans[pos.back()] = curpos++, pos.pop_back();
                    --l;
                    while (curpos < tmp && l > i)
                        ans[l--] = curpos++;
                    while (l > i)
                        pos.emplace_back(l--);
                    break;
                }
            }
        }
    }
    return ans;
}
