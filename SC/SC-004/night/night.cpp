#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
#define ll long long
using namespace std;
const int N = 255;
int tmp[N],col[N],a[N],s[N],b[N],n,m;
bool flag;
vector<int> res;
inline int S(int l,int r){return s[r]^s[l-1];}
struct node{int x,o;}f[N][N][3];
bool solve(int x,int yu)
{
    // cout << "solve " << x << ' ' << yu << endl;
    for(int i = 1;i <= n;i++)for(int j = 1;j <= m;j++)for(int d : {0,1,2})f[i][j][d] = {0,0};
    for(int i = x;i <= n;i++)if((i-x+1)%3 == yu&&b[1]==S(x,i))f[i][1][i==x] = {x,0};
    for(int i = 1;i < x;i++)if((i*2+n-x+1)%3 == yu&&b[1]==(S(1,i)^S(x,n)))f[i][1][i==1&&x==n] = {x,0};
    for(int i = x;i%n+1 != x;i = i%n+1)for(int j = 1;j < m;j++)for(int d : {0,1,2})if(f[i][j][d].x)
    {
        // cout << i << ' ' << j << ' ' << d << ' ' << f[i][j][d].x << ' ' << f[i][j][d].o << endl;
        if(i >= x)
        {
            for(int k = i+1;k <= n;k++)if((k-i)%3==yu&&S(i+1,k)==b[j+1]&&!(d==2&&k==i+1))
                f[k][j+1][i+1==k?1:d?2:0] = {i,d};
            for(int k = 1;k < x;k++)
            {
                int len = k+n-i;
                if((k*2+n-i)%3==yu&&(S(1,k)^S(i+1,n))==b[j+1]&&!(d==2&&len==1))
                    f[k][j+1][len==1?1:d?2:0] = {i,d};
            }
        }
        else
        {
            for(int k = i+1;k < x;k++)
                if((k-i)*2%3==yu&&S(i+1,k)==b[j+1]&&!(d==2&&i+1==k))
                    f[k][j+1][i+1==k?1:d?2:0] = {i,d};
        }
        // cout << i << ' ' << i%n+1 << ' ' << x << endl;
        if(i%n+1==x)break;
    }
    int ni = (x-2+n)%n+1,nj = m,no = 0;
    for(int o : {0,1,2})if(f[ni][nj][o].x)no = o;
    if(!f[ni][nj][no].x)return 0;
    // cout << ni << ' ' << nj << ' ' << no << endl;
    for(;nj;nj--)
    {
        node now = f[ni][nj][no];
        for(int i = now.x;;i = i%n+1)
        {
            col[i] = nj;
            if(i == ni)break;
        }
        ni = now.x;no = now.o;
    }
    for(int len = n;len > m;len--)
    {
        if(col[1] == col[2])
        {
            int tmp = col[1];res.push_back(1);
            for(int i = 1;i <= len-2;i++)col[i] = col[i+2];
            col[len-1] = tmp;
        }
        else
        {
            int tmp = col[len];res.push_back(2);
            for(int i = len-1;i;i--)col[i] = col[i-1];
            col[1] = tmp;
        }
    }
    return 1;
}
namespace baoli
{
    vector<int> now;
    void dfs(int l,int r)
    {
        if(r-l+1 == m)
        {
            bool tag = 1;
            for(int i = 1;i <= m;i++)tag &= a[l+i-1]==b[i];
            if(tag)res = now,flag = 1;
            return ;
        }
        int tmp = a[r+1];now.push_back(1);
        a[r+1] = a[l]^a[l+1];dfs(l+2,r+1);
        now.pop_back();a[r+1] = tmp;
        if(flag)return ;
        tmp = a[l-1];now.push_back(2);
        a[l-1] = a[r-1]^a[r];dfs(l-1,r-2);
        a[l-1] = tmp;now.pop_back();
    }
    void solve()
    {
        for(int i = 1;i <= n;i++)a[i+100] = a[i];
        dfs(1+100,n+100);
    }
}
void pri()
{
    if(!flag){puts("No");return ;}
    puts("Yes");for(int x : res)printf("%d ",x);
    puts("");
}
char buf[1<<21],*p1,*p2;
inline int rd()
{
    char c;int f = 1;
    while(!isdigit(c = getchar()))if(c=='-')f = -1;
    int x = c^48;
    while(isdigit(c = getchar()))x = x*10+(c^48);
    return x*f;
}
inline char gc()
{char c;while((c = getchar()) <= ' ');return c;}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    for(int C = rd(),T = rd();T--;)
    {
        n = rd();m = rd();res.clear();flag = 0;
        for(int i = 1;i <= n;i++)a[i] = rd(),s[i] = s[i-1]^a[i];
        for(int i = 1;i <= m;i++)b[i] = rd();
        if(n <= 16)
        {
            baoli::solve();
            pri();continue;
        }
        if(m == 1)
        {
            flag = s[n]==b[1];
            if(flag)for(int i = 1;i <= n-m;i++)res.push_back(1);
            pri();continue;
        }
        for(int i = 1;i <= n&&!flag;i++)for(int o : {1,2})
            if(solve(i,o)){flag = 1;pri();break;}
        if(!flag)pri();
    }
    return 0;
}