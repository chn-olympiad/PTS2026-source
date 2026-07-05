#include<iostream>
#include "perm.h"
using namespace std;
const int N = 30005;

int a[N],b[N];
bool vis[N];

void init(int c, int t)
{
    return;
}

vector<int> perm(int n) {
    for(int i=0;i<n;i++) a[i] = -1, b[i] = -1, vis[i] = 0;
    int lst = n, pos = 0;
    for(int i=1;i<n;i++)
    {
        int num = query(i,n-1); if(lst != num) a[i-1] = num;
        if(num == 0) {pos = i - 1; break;}
        lst = num;
        if(i == n - 1 && num == 1) a[i] = 0, pos = i;
    }
    lst = n;
    for(int i=n-2;i>=pos;i--)
    {
        int num = query(0,i); if(lst != num) a[i+1] = num;
        if(num == 0) break;
        lst = num;
    }
    // cout << pos << '\n';
    // for(int i=0;i<n;i++) cout << a[i] << " "; cout << '\n';
    for(int i=0;i<n;i++) b[a[i]] = i, vis[a[i]] = 1;
    int l = pos, r = pos, k = 1;
    for(int i=1;i<n;i++)
        if(b[i] != -1)
        {
            if(b[i] < l)
            {
                for(int j=l-1;j>b[i];j--)
                {
                    while(vis[k]) k++;
                    a[j] = k; vis[k] = 1; k++;
                }
                l = b[i];
            }
            else
            {
                for(int j=r+1;j<b[i];j++)
                {
                    while(vis[k]) k++;
                    a[j] = k; vis[k] = 1; k++;
                }
                r = b[i];
            }
        }
    // for(int i=0;i<n;i++) cout << a[i] << " "; cout << '\n';
    for(int j=l-1;j>=0;j--)
    {
        while(vis[k]) k++;
        a[j] = k; vis[k] = 1; k++;
    }
    for(int j=r+1;j<n;j++)
    {
        while(vis[k]) k++;
        a[j] = k; vis[k] = 1; k++;
    }
    // for(int i=0;i<n;i++) cout << a[i] << " "; cout << '\n';
    vector<int> ans;
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
