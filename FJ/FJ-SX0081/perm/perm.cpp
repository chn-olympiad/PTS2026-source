#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

const int N = 3e4 + 5;
int h,st[N],ve[N];

//int query(int l,int r) ;
/*
int query1(int l,int r,int n)
{
    if(l >= 0 && l < n && r >= 0 && r < n) return query(l,r);
    cout << "Caillo\n";
    return n;
}
*/
vector<int> perm(int n)
{
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);

    vector<int> ve1;
    ve1.clear();
    //if(n == 0) return ve1;
    for(int i = 0; i < n; i++)
       ve[i] = -1;
    int l = 0,r = n - 1;
    while(l < r)
    {
        int mid = (l + r) >> 1;
        if(query(l,mid) >= 1) r = mid;
        else l = mid + 1;
    }
    ve[l] = 0;
    // cout << n << "\n";
    // cout << l << "\n";
    int l1,r1; l1 = r1 = l;
    for(int i = 1; i < n; )
    {
        if(query(0,r1) >= i + 1)
        {
            int l2 = 0,r2 = l1 - 1,res = l1 - 1;
            while(l2 <= r2)
            {
                int mid = (l2 + r2) >> 1;
                //if(i == 2) cout << l2 << " " << r2 << "\n";
                if(query(mid,r1) < i + 1) r2 = mid - 1;
                else l2 = mid + 1,res = mid;
            }
            int mex = query(res,r1);
            if(mex >= i + 1)
            {
                ve[res] = i;
                for(int j = res; j <= l1; j++)
                    if(ve[j] == -1) st[++h] = j;
                l1 = res;
                for(int j = i + 1; j < mex; j++)
                    ve[st[h--]] = j;
                
                // if(i == 2)
                //     cout << l1 << " " << r1 << "\n";
                i = mex;
                continue;
            }
        }
        else
        {
            int l2 = r1 + 1,r2 = n - 1,res = r1 + 1;
            while(l2 <= r2)
            {
                int mid = (l2 + r2) >> 1;
                if(query(l1,mid) >= i + 1) r2 = mid - 1,res = mid;
                else l2 = mid + 1;
            }
            int mex = query(l1,res);
            if(mex >= i + 1)
            {
                ve[res] = i;
                for(int j = r1; j <= res; j++)
                    if(ve[j] == -1) st[++h] = j;
                r1 = res;
                for(int j = i + 1; j < mex; j++)
                    ve[st[h--]] = j;
                // if(i == 1)
                //     cout << l1 << " " << r1 << "\n";
                i = mex;
            }
        }
        
    }
    //cout << query(1,5) << "\n";
    
    // for(int i = 1; i <= n; i++)
    //     ve.push_back(i);
    
    // ve1.push_back(4);
    // ve1.push_back(2);
    // ve1.push_back(3);
    // ve1.push_back(5);
    // ve1.push_back(0);
    // ve1.push_back(1);
    

    for(int i = 0; i < n; i++)
        ve1.push_back(ve[i]);
    for(int i = 0; i < n; i++)
        ve[i] = -1;
    
    // for(auto i : ve1)
    //      cout << i << " ";
    // cout << "\n";
    return ve1;
}

void init(int c,int t)
{
    freopen("perm.in","r",stdin);
    freopen("perm.out","w",stdout);
    //int n;
    //cout << "Caillo\n";
    //cout << t << "\n";
    //while(t--) perm(n);
}

