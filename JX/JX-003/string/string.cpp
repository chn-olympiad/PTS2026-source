#include<bits/stdc++.h>
using namespace std;
/*
g++ string.cpp -std=gnu++14 -O2 -static -o string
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
const int N=210,K=20010,inf=1e9+10;
int c,T,n,k,len,i,j;
char s[N],t[N],ans[K];
int f[K],pre[K],v[K];
bool r;
bool eq(int l,int r)
{
    int i;
    if (r-l+1!=n) return false;
    for (i=l;i<=r;i++)
    {
        if (t[i]!=s[i-l+1]) return false;
    }
    return true;
}
bool smal(int l,int r)
{
    int i;
    for (i=l;i<=r;i++)
    {
        if (t[i]>s[i-l+1]) return false;
        if (t[i]<s[i-l+1]) return true;
    }
    return r-l+1<n;
}
bool check()
{
    int i,l,r,res=0;
    bool flag=false;
    for (i=1;i<=len-n+1;i++)
    {
        if (eq(i,i+n-1))
        {
            flag=true;
            break;
        }
    }
    if (!flag) return false;
    for (l=1;l<=len;l++)
    {
        for (r=l;r<=len;r++)
        {
            if (smal(l,r)) res++;
            if (res>k) return false;
        }
    }
    if (res!=k) return false;
    return true;
}
void dfs(int dep)
{
    if (r) return;
    if (dep>len)
    {
        if (!r&&check())
        {
            r=true;
            int i;
            for (i=1;i<=len;i++) ans[i]=t[i];
        }
        return;
    }
    t[dep]='0';
    dfs(dep+1);
    t[dep]='1';
    dfs(dep+1);
}
void work()
{
    scan>>n>>k;
    scanf("%s",s+1);
    if (c<=3)
    {
        r=false;
        for (len=n;len<=15;len++) 
        {
            dfs(1);
            if (r) break;
        }
        if (!r) puts("Impossible");
        else
        {
            for (i=1;i<=len;i++) printf("%c",ans[i]);
            puts("");
        }
        return;
    }
    for (i=0;i<=k;i++) f[i]=inf;
    for (i=1;;i++)
    {
        if (i<n) v[i]=i*(i-1)/2+i;
        else v[i]=(i-n+1)*(n-1)+(n-1)*(n-2)/2+n-1;
        if (v[i]>k) break;
        if (i>=n)
        {
            if (i<f[v[i]])
            {
                f[v[i]]=i;
                pre[v[i]]=i;
            }
        }
    }
    for (i=1;i<=k;i++)
    {
        for (j=1;v[j]<=i;j++) 
        {
            if (f[i-v[j]]+j+1<f[i])
            {
                f[i]=f[i-v[j]]+j+1;
                pre[i]=j;
            }
        }
    }
    if (f[k]==inf){puts("Impossible");return;}
    len=0;
    while (k)
    {
        for (i=1;i<=pre[k];i++) ans[++len]='0';
        ans[++len]='1';
        k-=v[pre[k]];
    }
    for (i=len-1;i>=1;i--) printf("%c",ans[i]);
    puts("");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scan>>c>>T;
    while (T--) work();
    return 0;
}