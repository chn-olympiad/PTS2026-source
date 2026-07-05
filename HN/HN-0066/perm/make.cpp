#include<bits/stdc++.h>
#define pii std::pair<int,int>
#define maxn 300005
std::mt19937 rad;
int a[maxn];
int main()
{
    freopen("perm.in","w",stdout);
    int n = 100;rad.seed(time(0));
    printf("0 1\n%d\n",n);
    for(int i = 0;i<n;++i)a[i] = i;
    std::shuffle(a,a+n,rad);
    for(int i = 0;i<n;++i)printf("%d ",a[i]);
    return 0;
}
