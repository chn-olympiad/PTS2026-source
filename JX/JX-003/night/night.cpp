#include<bits/stdc++.h>
using namespace std;
/*
g++ night.cpp -std=gnu++14 -O2 -static -o night
*/
struct FSI{
    template<typename T>
    FSI& operator >> (T &res){
        res=0;T f=1;char ch=getchar();
        while (!isdigit(ch)){if (ch=='-') f=-1;ch=getchar();}
        while (isdigit(ch)){res=res*10+ch-'0';ch=getchar();}
        res*=f;
        return *this;
    }
}scan;
const int N=260;
int c,T,n,m,i,j,a[N],b[N],sum,op[N],t[N],pos;
bool r;
deque<int> q;
bool check()
{
    int i;
    for (i=1;i<=m;i++)
    {
        if (q[i-1]!=b[i]) return false;
    }
    return true;
}
void dfs(int dep)
{
    if (r) return;
    if (dep>n-m)
    {
        if (check())
        {
            r=true;
            int i;
            for (i=1;i<=n-m;i++) op[i]=t[i];
        }
        return;
    }
    t[dep]=1;
    int a=q.front();
    q.pop_front();
    int b=q.front();
    q.pop_front();
    q.push_back(a^b);
    dfs(dep+1);
    q.push_front(b);
    q.push_front(a);
    q.pop_back();
    t[dep]=2;
    a=q.back();
    q.pop_back();
    b=q.back();
    q.pop_back();
    q.push_front(a^b);
    dfs(dep+1);
    q.push_back(b);
    q.push_back(a);
    q.pop_front();
}
bool ck(int pos)
{
    int i,tpos,A,B;
    if (a[pos]==b[1])
    {
        while (!q.empty()) q.pop_front();
        for (i=1;i<=n;i++) q.push_front(a[i]);
        tpos=pos;
        for (i=1;i<=n-m;i++)
        {
            if (tpos>=3)
            {
                A=q.front();
                q.pop_front();
                B=q.front();
                q.pop_front();
                q.push_back(A^B);
                op[i]=1;
                tpos-=2;
            }
            else
            {
                A=q.back();
                q.pop_back();
                B=q.back();
                q.pop_back();
                q.push_front(A^B);
                op[i]=2;
                tpos++;
            }
        }
        if (check()) return true;
    }
    if (a[pos]==b[2])
    {
        while (!q.empty()) q.pop_front();
        for (i=1;i<=n;i++) q.push_front(a[i]);
        tpos=pos;
        for (i=1;i<=n-m;i++)
        {
            if ((n-i)-tpos<2)
            {
                A=q.front();
                q.pop_front();
                B=q.front();
                q.pop_front();
                q.push_back(A^B);
                op[i]=1;
                tpos-=2;
            }
            else
            {
                A=q.back();
                q.pop_back();
                B=q.back();
                q.pop_back();
                q.push_front(A^B);
                op[i]=2;
                tpos++;
            }
        }
        if (check()) return true;
    }
    return false;
}
void work()
{
    scan>>n>>m;
    for (i=1;i<=n;i++) scan>>a[i];
    for (i=1;i<=m;i++) scan>>b[i];
    if (c<=2)
    {
        r=false;
        while (!q.empty()) q.pop_front();
        for (i=1;i<=n;i++) q.push_back(a[i]);
        dfs(1);
        if (!r) puts("No");
        else
        {
            puts("Yes");
            for (i=1;i<=n-m;i++) printf("%d ",op[i]);
            puts("");
        }
        return;
    }
    if (c==3)
    {
        sum=0;
        for (i=1;i<=n;i++) sum^=a[i];
        if (sum==b[1])
        {
            puts("Yes");
            for (i=1;i<=n-1;i++) printf("1 ");
            puts("");
        }
        else puts("No");
        return;
    }
    if (c>=4&&c<=6)
    {
        if (n<=15)
        {
            r=false;
            while (!q.empty()) q.pop_front();
            for (i=1;i<=n;i++) q.push_back(a[i]);
            dfs(1);
            if (!r) puts("No");
            else
            {
                puts("Yes");
                for (i=1;i<=n-m;i++) printf("%d ",op[i]);
                puts("");
            }
            return;
        }
        sum=0;
        for (i=1;i<=n;i++) sum^=a[i];
        for (i=1;i<=n;i++)
        {
            if ((a[i]==b[1]&&(sum^a[i])==b[2])||(a[i]==b[2]&&(sum^a[i])==b[1]))
            {
                pos=i;
                if (ck(pos))
                {
                    puts("Yes");
                    for (j=1;j<=n-m;j++) printf("%d ",op[j]);
                    puts("");
                    return;
                }
            }
        }
        puts("No");
        return;
    }
    if ((n-m)%3!=0){puts("No");return;}
    while (!q.empty()) q.pop_front();
    for (i=1;i<=n;i++) q.push_back(a[i]);
    for (i=1;i<=(n-m)/3;i++)
    {
        int A=q.back();
        q.pop_back();
        int B=q.back();
        q.pop_back();
        q.push_front(A^B);
        A=q.back();
        q.pop_back();
        B=q.back();
        q.pop_back();
        q.push_front(A^B);
        A=q.front();
        q.pop_front();
        B=q.front();
        q.pop_front();
        q.push_back(A^B);
    }
    if (check())
    {
        puts("Yes");
        for (i=1;i<=(n-m)/3;i++) printf("2 2 1 ");
        puts("");
    }
    else puts("No");
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    scan>>c>>T;
    while (T--) work();
    return 0;
}