#include "perm.h"
#include <bits/stdc++.h>

using namespace std;
const int MAXN = 30002;

int C;
void init(int c,int t)
{
    C = c;
    return;
} 

map <pair <int,int>,int> mp;
int my_query(int l,int r)
{
    // cout << l << " " << r << endl;
    if(l > r) return -1;
    if(mp.find(make_pair(l,r)) != mp.end())
        return mp[make_pair(l,r)];
    int v = query(l,r);
    mp[make_pair(l,r)] = v;
    return v;
}

int BinSearch0(int l,int r)
{
    if(l == r)
        return l;
    
    int mid = (l + r) / 2;
    if(my_query(l,mid) != 0)
        return BinSearch0(l,mid);
    else
        return BinSearch0(mid + 1,r);
}

int arr[MAXN];
deque <int> deq;
vector <int> ans;
vector <int> perm(int n)
{
    mp.clear();
    ans.clear();
    while(!deq.empty()) deq.pop_back();
    for(int i = 0;i <= n;i++) arr[i] = -1;

    int p0 = BinSearch0(0,n - 1),p1 = -1;
    if(my_query(p0,n - 1) > 1)
    {
        if(p0 + 1 == n - 1 || my_query(p0,p0 + 1) == 2) p1 = p0 + 1;
        else
        {
            p1 = p0 + 1;
            for(int i = 15;i >= 0;i--)
                if(p1 + (1 << i) <= n - 1 && my_query(p0,p1 + (1 << i)) == 1)
                    p1 += (1 << i);
            p1++;
        }
    }
    else
    {
        if(p0 - 1 == 0 || my_query(p0 - 1,p0) == 2) p1 = p0 - 1;
        else
        {
            p1 = p0 - 1;
            for(int i = 15;i >= 0;i--)
                if(p1 - (1 << i) >= 0 && my_query(p1 - (1 << i),p0) == 1)
                    p1 -= (1 << i);
            p1--;
        }
    }

    arr[p0] = 0,arr[p1] = 1;
    int l = p0,r = p1;
    if(l > r) swap(l,r);
    int val = my_query(l,r);
    for(int i = l + 1;i <= r - 1;i++)
        deq.push_back(i);
    for(int i = 2;i < val;i++)
    {
        int p = deq.front();
        deq.pop_front();
        arr[p] = i;
    }

    // cout << "p0: " << p0 << " p1: " << p1 << endl;
    // cout << "------------------\n";
    while(l != 0 || r != n - 1)
    {
        if(my_query(0,r) > val) //left
        {
            int p = l - 1;
            if(p != 0 && my_query(p,r) == val)
            {
                for(int i = 15;i >= 0;i--)
                    if(p - (1 << i) >= 0 && my_query(p - (1 << i),r) == val)
                        p -= (1 << i);
                p--;
            }

            int vv = my_query(p,r);
            arr[p] = val;
            for(int i = l - 1;i >= p + 1;i--)
                deq.push_front(i);
            for(int i = val + 1;i <= vv - 1;i++)
            {
                int pp = deq.front();
                deq.pop_front();
                arr[pp] = i;
            }
            val = vv;
            l = p;
        }
        else //right
        {
            int p = r + 1;
            if(p != n - 1 && my_query(l,p) == val)
            {
                for(int i = 15;i >= 0;i--)
                    if(p + (1 << i) <= n - 1 && my_query(l,p + (1 << i)) == val)
                        p += (1 << i);
                p++;
            }

            int vv = my_query(l,p);
            arr[p] = val;
            for(int i = r + 1;i <= p - 1;i++)
                deq.push_back(i);
            for(int i = val + 1;i <= vv - 1;i++)
            {
                int pp = deq.front();
                deq.pop_front();
                arr[pp] = i;
            }
            val = vv;
            r = p;
        }

        // cout << l << " " << r << " " << val << " | " << endl;
        // for(int i = 0;i <= n - 1;i++)
        //     cout << arr[i] << " ";
        // cout << endl;
        // cout << "------------\n";
    }

    for(int i = 0;i <= n - 1;i++)
        ans.push_back(arr[i]);
    
    // cout << "my_answer: ";
    // for(int i = 0;i <= n - 1;i++)
    //     cout << arr[i] << " ";
    // cout << endl;
    return ans;
}

//g++ grader1.cpp 1.cpp -o perm -std=gnu++14 -O2 -static && ./perm
//grader TLE!!???