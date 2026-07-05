/*#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read()
{

    int inp=0,sign=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-') sign=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        inp=inp*10+ch-'0';
        ch=getchar();
    }
}
signed main()
{
    //freopen("test.in","r",stdin);
    //freopen("test.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    return 0;
}*/
#include <bits/stdc++.h>
#include "perm.h"
void init(int c, int t){
    return;
}
struct node{
    int val,id;
}mn[1000005];
bool cmp(node a,node b){
    return a.val>b.val;
}
std::vector<int> perm(int n)
{

    std::vector<int> ans;
    std::queue<int> que;
    int arr[1000005],lastans=-1,k,book[1000005];
    for(int i=0;i<=n-1;i++) arr[i]=-1,book[i]=0,mn[i].id=i,mn[i].val=0;
    arr[0]=query(1,n-1),arr[n-1]=query(0,n-2);
    book[arr[0]]=book[arr[n-1]]=1;
    //A
    if(!arr[0])
    {
        for(int i=n-3;i>=0;i--)
        {
            k=query(0,i);
            if(k!=lastans) arr[i+1]=k,book[k]=1;
            lastans=k;
        }
        for(int i=n-1;i>=0;i--) if(!book[i]) que.push(i);
        for(int i=n-1;i>=0;i--) if(arr[i]==-1) arr[i]=que.front(),que.pop();
    }

    else
    {
        lastans=arr[n-1];
        for(int i=n-3;i>=0;i--)
        {
            k=query(0,i);
            if(k!=lastans) arr[i+1]=k,book[k]=1;
            mn[i+1].val=std::max(mn[i+1].val,k);
            lastans=k;
        }
        lastans=arr[0];
        for(int i=2;i<=n-1;i++)
        {
            k=query(i,n-1);
            if(k!=lastans) arr[i-1]=k,book[k]=1;
            mn[i-1].val=std::max(mn[i-1].val,k);
            lastans=k;
        }
        for(int i=n-1;i>=0;i--) if(!book[i]) que.push(i);
        std::sort(mn,mn+n,cmp);
        for(int i=0;i<=n-1;i++)
        {
            if(arr[mn[i].id]!=-1) continue;
            arr[mn[i].id]=que.front(),que.pop();
        }
    }
    for(int i=0;i<n;i++) ans.push_back(arr[i]);
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/
