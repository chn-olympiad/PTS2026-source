#include<bits/stdc++.h>
using namespace std;
#include "perm.h"
void init(int c, int t) {
    return;
}
bitset<30010> book;
vector<int> perm(int n) 
{
    book.reset();
    vector<int> a(n,-1);
    vector<int> ans(n,-1);
    int p=0;
    while(p<n-1)
    {
        int k=query(p+1,n-1);
        a[p]=k;
        if(!k) break;
        p++;
    }
    for(int i=n-1;i>p;i--) a[i]=query(0,i-1);
    ans[p]=0;
    for(int i=0;i<p;i++) if(!i||a[i]!=a[i-1]) ans[i]=a[i];
    for(int i=n-1;i>p;i--) if(i==n-1||a[i]!=a[i+1]) ans[i]=a[i];
    vector<int> pos;
    for(int i=0;i<n;i++) 
        if(ans[i]==-1) pos.push_back(i);
        else book[ans[i]]=1;
    auto cmp=[&](int x,int y){return a[x]>a[y];};
    sort(pos.begin(),pos.end(),cmp);
    int q=n-1;
    for(int i:pos)
    {
        while(book[q]) q--;
        ans[i]=q--;
    }
    return ans;
}
