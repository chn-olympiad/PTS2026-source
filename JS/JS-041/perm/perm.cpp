#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
bool isA, isB, isC;
void init(int c, int t) {
    if(c == 9 || c == 10) isA = 1;
    if(c == 11 || c == 12) isB = 1;
    if(c == 13 || c == 14) isC = 1;
    return;
}
vector<int> perm(int n) {
    int l = 0, r = n - 1, mid, res = -1;
    if(!isA)
    {
        while(l <= r)
        {
            mid = (l + r) >> 1;
            if(query(0, mid) > 0) res = mid, r = mid - 1;
            else l = mid + 1;
        }
    }
    else res = 0;
    int lb = res, rb = res, mex = 1;
    //cout << lb << ' ' << rb << ' ' << mex << '\n';
    vector<int> ans;
    for(int i = 0; i < n; i++) ans.push_back(0);
    vector<int> rem;
    auto movl = [&](int op = 0)
    {
        if(!op)
        {
            int w = query(0, rb);
            if(w == mex) return 0;
        }
        lb--;
        int lst;
        if(isB)
        {
            lst = mex + 1;
        }
        else
        {
            if(isC)
            {
                int l = 0, r = lb, res = -1, mid;
                while(l <= r)
                {
                    mid = (l + r) >> 1;
                    if(query(mid, rb) > mex) res = mid, l = mid + 1;
                    else r = mid - 1;
                }
                for(int i = lb; i > res; i--) rem.push_back(i);
                lb = res;
                lst = query(res, rb);
            }
            else while((lst = query(lb, rb)) == mex) rem.push_back(lb), lb--;
        }
        ans[lb] = mex;
        mex++;
        while(mex < lst)
        {
            ans[rem.back()] = mex;
            mex++;
            rem.pop_back();
        }
        return 1;
    };
    auto movr = [&](int op = 0)
    {
        if(!op)
        {
            int w = query(lb, n - 1);
            if(w == mex) return 0;
        }
        rb++;
        int lst;
        if(isB)
        {
            lst = mex + 1;
        }
        else
        {
            if(isC)
            {
                int l = rb, r = n - 1, res = -1, mid;
                while(l <= r)
                {
                    mid = (l + r) >> 1;
                    if(query(lb, mid) > mex) res = mid, r = mid - 1;
                    else l = mid + 1;
                }
                for(int i = rb; i < res; i++) rem.push_back(i);
                rb = res;
                lst = query(lb, res);
            }
            else while((lst = query(lb, rb)) == mex) rem.push_back(rb), rb++;
        }
        ans[rb] = mex;
        mex++;
        while(mex < lst)
        {
            ans[rem.back()] = mex;
            mex++;
            rem.pop_back();
        }
        return 1;
    };
    while(lb > 0 && rb < n - 1)
    {
        if(rnd() & 1)
        {
            if(!movl()) movr(1);
        }
        else
        {
            if(!movr()) movl(1);
        }
    }
    while(lb > 0) movl(1);
    while(rb < n - 1) movr(1);
    return ans;
}
