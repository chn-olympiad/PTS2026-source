#include "perm.h"

#include <cstdio>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <set>
#include <map>
#include <stack>
#include <queue>
#include <vector>
#include <bitset>
#include <cstdlib>
#include <ctime>
#include <random>
#define ll long long
#define o1 first
#define o2 second
#define omp make_pair
#define opb push_back
#define opc pop_back()
#define y1 Tokai_Teio
#define y2 Mejiro_McQueen
#define inf 3423423423423423422ll
#define MAX_N 522222

using namespace std;

int n;
vector<int> res;
int pre[MAX_N], suf[MAX_N];
set<int> st;

int getmin(int l, int r)
{
    //printf("getmin %d %d\n", l, r);
    if(!l && r == n - 1)
        return 0;
    if(r == n - 1)
    {
        //printf("query %d %d\n", 0, l - 1);
        return query(0, l - 1);
    }
    if(!l)
    {
        //printf("query %d %d\n", r + 1, n - 1);
        return query(r + 1, n - 1);
    }
    return -1;
}

void oM()
{
    int p = 0;
    for(int i = 0; i < n; i++)
    {
        pre[i] = getmin(0, i);
        p = i;
        if(!pre[i])
            break;
    }
    for(int i = n - 1; i > p; i--)
        suf[i] = getmin(i, n - 1);
    for(int i = 0; i < n; i++)
        st.insert(i);
    for(int i = 0; i < p; i++)
        st.erase(pre[i]);
    for(int i = n - 1; i > p; i--)
        st.erase(suf[i]);
    st.erase(0);
    res.clear();
    for(int i = 0; i < n; i++)
        res.opb(0);
    res[p] = 0;
    int l = 0, r = n - 1;
    while(l < p || r > p)
        if(l < p && (r == p || pre[l] > suf[r]))
        {
            if(!l || pre[l] != pre[l - 1])
                res[l] = pre[l];
            else
                res[l] = *st.upper_bound(pre[l]), st.erase(res[l]);
            l++;
        }
        else
        {
            if(r == n - 1 || suf[r] != suf[r + 1])
                res[r] = suf[r];
            else
                res[r] = *st.upper_bound(suf[r]), st.erase(res[r]);
            r--;
        }
}

void oC()
{
    for(int i = 0; i <= n; i++)
        pre[i] = suf[i] = 0;
    st.clear();
}

void oE()
{
    ;
}

void init(int c, int t)
{
    oE();
}

std::vector<int> perm(int N)
{
    n = N;
    oM();
    oC();
    return res;
}
