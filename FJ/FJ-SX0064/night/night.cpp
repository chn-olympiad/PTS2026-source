#include<bits/stdc++.h>
#define endl '\n'
#define N 256
#define MOD 1000000009
using namespace std;
constexpr int bas=383,inv=548302877;
int n,m,a[N],b[N],pw[N],targ;
int now,now_len;
deque<int> dq;
inline void push_fr(int x)
{
    dq.push_front(x);
    now=(1ll*pw[now_len]*x+now)%MOD,now_len++;
}
inline void push_bk(int x)
{
    dq.push_back(x);
    now=(1ll*now*bas+x)%MOD,now_len++;
}
inline int pop_fr()
{
    int x=dq.front(); dq.pop_front();
    now_len--,now=(now-1ll*pw[now_len]*x%MOD+MOD)%MOD;
    return x;
}
inline int pop_bk()
{
    int x=dq.back(); dq.pop_back();
    now=(now-x+MOD)%MOD,now=1ll*inv*now%MOD,now_len--;
    return x;
}
int find_ans;
vector<int> vec;
void dfs()
{
    if(find_ans)return;
    if(now_len==m)
    {
        if(now==targ)
        {
            printf("Yes\n");
            for(int i:vec)printf("%d ",i);
            putchar(10),find_ans=1;
        }
        return;
    }
    int v1=pop_fr(),v2=pop_fr();
    push_bk(v1^v2),vec.push_back(1),dfs();
    pop_bk(),push_fr(v2),push_fr(v1),vec.pop_back();

    v1=pop_bk(),v2=pop_bk();
    push_fr(v1^v2),vec.push_back(2),dfs();
    pop_fr(),push_bk(v2),push_bk(v1),vec.pop_back();
}
void solve()
{
    vec.clear();
    while(dq.size())dq.pop_back();
    scanf("%d%d",&n,&m),pw[0]=1;
    for(int i=1;i<N;i++)pw[i]=1ll*pw[i-1]*bas%MOD;
    for(int i=1;i<=n;i++)scanf("%d",&a[i]);
    for(int i=1;i<=m;i++)scanf("%d",&b[i]);
    int ax=0,bx=0;
    for(int i=1;i<=n;i++)ax^=a[i];
    for(int i=1;i<=m;i++)bx^=b[i];
    if(ax!=bx)return printf("No\n"),(void)0;
    if(m==1)
    {
        printf("Yes\n");
        for(int i=1;i<n;i++)printf("1%c"," \n"[i==n-1]);
        return;
    }
    targ=0;
    for(int i=1;i<=m;i++)targ=(1ll*targ*bas+b[i])%MOD;
    now=0;
    for(int i=1;i<=n;i++)
        dq.push_back(a[i]),now=(1ll*now*bas+a[i])%MOD;
    now_len=n,find_ans=0;
    dfs();
    if(!find_ans)printf("No\n");
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int _,T; scanf("%d%d",&_,&T);
    while(T--)solve();
    return 0;
}
