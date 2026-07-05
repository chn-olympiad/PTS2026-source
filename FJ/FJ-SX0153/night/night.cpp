#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[255],b[255];
int t[255];
vector<int> ans;
bool dfs(int l,int r)
{
    // if(r-l+1<0) return false;
    // cout << r-l+1 << endl;
    if(r-l+1==m)
    {
        bool bb=1;
        for(int i=1;i<=m;i++) if(t[l-1+i]!=b[i]) bb=0;
        return bb;
    }
    int tmp1=t[l],tmp2=t[l+1];
    t[r+1]=t[l]^t[l+1];
    if(dfs(l+2,r+1))
    {
        ans.push_back(1);
        return true;
    }
    t[l]=tmp1,t[l+1]=tmp2;
    tmp1=t[r],tmp2=t[r-1];
    t[l-1]=t[r]^t[r-1];
    if(dfs(l-1,r-2))
    {
        ans.push_back(2);
        return true;
    }
    t[r]=tmp1,t[r-1]=tmp2;
    return false;
}
void solve1()
{
    // cout << " " << n << endl;
    int ll=100,rr=100+n-1;
    for(int i=1;i<=n;i++) t[99+i]=a[i];
    bool bb=dfs(ll,rr);
    if(bb)
    {
        printf("Yes\n");
        while(ans.size()) printf("%d ",ans.back()),ans.pop_back();
        printf("\n");
    }
    else printf("No\n");
}
// void solve2()
// {
//     int ans=0;
//     for(int i=1;i<=n;i++) 
// }
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int tp,T;
    scanf("%d%d",&tp,&T);
    while(T--)
    {
        ans.clear();
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;i++) scanf("%d",&a[i]);
        for(int i=1;i<=m;i++) scanf("%d",&b[i]);
        if(tp>=1 && tp<=2)
        {
            solve1();
            continue;
        }
        if(m==1)
        {
            int ans=0;
            for(int i=1;i<=n;i++) ans^=a[i];
            if(ans==b[1])
            {
                printf("Yes\n");
                for(int i=1;i<n;i++) printf("1 ");
                printf("\n");
            }
            else
            {
                printf("No\n");
            }
            continue;
        }
        // if(m==2)
        // {
        //     solve2();
        //     continue;
        // }
    }
    return 0;
}