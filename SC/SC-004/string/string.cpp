#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <bitset>
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
#define ll long long
using namespace std;
const int N = 205,K = 3005;
bool st;
int ans[K],a[N],p[N],c[N],b[N][2],s[N][2],n,k,tot;
bitset<K> F[4000000],tmp,B;
int id[K][80][N][2],sum[80][N][2];
bool ed;
bool pre()
{
    int sum = n-1;
    for(int i = 2;i <= n;i++)
    {
        int j = i;
        while(j <= n&&a[j] == a[j-i+1])j++;
        sum += j-i+(a[j]<a[j-i+1])*(n-j+1);
    }
    return sum <= k;
}
inline int nw(){F[++tot].reset();return tot;}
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
     freopen("string.in","r",stdin);
     freopen("string.out","w",stdout);
    // cerr << (&st-&ed)/1024.0/1024.0 << endl;
    for(int C = rd(),T = rd();T--;)
    {
        n = rd();k = rd();tot = 0;B.reset();
        memset(id,0,sizeof id);
        for(int i = 0;i <= k;i++)B[i] = 1;
        for(int i = 1;i <= n;i++)a[i] = gc()-'0';
        if(!pre()){puts("Impossible");continue;}
        for(int i = 2,j = 0;i <= n;i++)
        {
            while(j&&a[j+1] != a[i])j = p[j];
            p[i] = (j += a[j+1]==a[i]);
        }
        for(int i = 0;i <= n;i++)
        {
            c[i] = 0;for(int j = i;j;j = p[j])c[i] += j<n;
            for(int o : {0,1})
            {
                int x = i,y = 0;
                while(x&&(x == n||a[x+1] != o))x = p[x];
                for(int j = i;j;j = p[j])y += j<n&&a[j+1]&&!o;
                b[i][o] = x+=(a[x+1]==o);s[i][o] = y+(a[1]&&!o);
            }
        }
        for(int i = 0;i <= 77;i++)for(int j = 0;j <= n;j++)for(int o : {0,1})sum[i][j][o] = nw();
        id[0][0][0][0] = nw();F[id[0][0][0][0]][0] = 1;
        F[sum[0][0][0]] |= F[id[0][0][0][0]];
        int lt = 0,li = 0,lj = 0,lo = 0,lk = k;
        for(int t = 1;t <= k*2;t++)
        {
            for(int i = 0;i <= 77;i++)for(int j = 0;j <= n;j++)for(int o : {0,1})if(id[t-1][i][j][o])for(int d : {0,1})
            {
                int ni = i+s[j][d],nj = b[j][d],no = o|(nj==n);
                if(ni > 77||ni+c[nj] > k)continue;
                tmp = F[id[t-1][i][j][o]];tmp = (tmp<<ni+c[nj])&B;
                if((tmp&F[sum[ni][nj][no]]).count()==tmp.count())continue;
				int &now = id[t][ni][nj][no];
				if(!now)now = nw();
                F[now] |= tmp;
            }
            bool you = 0;
            for(int i = 0;i <= 77;i++)for(int j = 0;j <= n;j++)for(int o : {0,1})if(id[t][i][j][o])
            {
                you = 1;
                F[sum[i][j][o]] |= F[id[t][i][j][o]];
                if(o&&F[id[t][i][j][o]][k])lt = t,li = i,lj = j,lo = o;
            }
            if(!you)break;
            if(lt)break;
        }
        if(!lt){puts("Impossible");continue;}
        for(int t = lt;t;t--)
        {
            bool flag = 0;
            for(int i = 0;i <= 77&&!flag;i++)for(int j = 0;j <= n&&!flag;j++)for(int o : {0,1})if(id[t-1][i][j][o]&&!flag)
                for(int d : {0,1})if(!flag)
                {
                    int ni = i+s[j][d],nj = b[j][d],no = o|(nj==n);
                    if(ni == li&&nj == lj&&no == lo&&lk-ni-c[nj] >= 0&&F[id[t-1][i][j][o]][lk-ni-c[nj]])
                        flag = 1,li = i,lj = j,lo = o,lk -= ni+c[nj],ans[t] = d;
                }
        }
        for(int i = 1;i <= lt;i++)putchar(ans[i]+'0');
        putchar('\n');
    }
    return 0;
}