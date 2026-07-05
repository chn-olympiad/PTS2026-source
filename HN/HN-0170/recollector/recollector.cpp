#include <iostream>
#include <algorithm>
#include <vector>
#define int long long
using namespace std;
int n,m,id,k,T = 1,ans[500005],qing[500005],yu[500005],dep[500005];//ansi:zhonglianchangduqiwang qingi:qingbiangeshuqiwang
int gailv[5005][5005],total[50005];//zhonglianchangwei[i]degailv
const int mod = 998244353;
string s,t;
vector<int>ve[30005];
int fpow(int x,int y)
{
    int v = 1;
    while(y)
    {
        if(y & 1)v = v * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return v;
}
void dfs(int x,int fa)
{
    ans[x] = 0,dep[x] = 1;
    for(int i = 0;i < ve[x].size();i ++)
        if(ve[x][i] != fa)
        {
            dfs(ve[x][i],x);
            dep[x] = max(dep[x],dep[ve[x][i]] + 1);
        }
    for(int i = 1;i <= n;i ++)gailv[x][i] = 0;
    int sum = 0;
    for(int i = 0;i < ve[x].size();i ++)
        if(ve[x][i] != fa)sum = (sum + ans[ve[x][i]]) % mod;
    int frow = fpow(sum,mod - 2);
    //cout << "" << x << " " << frow << '\n';
    for(int i = 0;i < ve[x].size();i ++)
    {
        if(ve[x][i] == fa)continue ;
        for(int j = 2;j <= dep[x];j ++)
            gailv[x][j] = (gailv[x][j] + gailv[ve[x][i]][j - 1] % mod * ans[ve[x][i]] % mod * frow % mod) % mod;
    }
    if(!ve[x].size() || (ve[x].size() == 1 && ve[x][0] == fa))gailv[x][1] ++,gailv[x][1] %= mod;
    for(int j = 1;j <= dep[x];j ++)
        ans[x] = (ans[x] + j * gailv[x][j]) % mod;
    for(int i = 0;i < ve[x].size();i ++)
    {
        if(ve[x][i] == fa)continue ;
        int roar = 0;
        for(int j = 1;j <= dep[x];j ++)
            roar += (gailv[ve[x][i]][j - 1] % mod * ans[ve[x][i]] % mod * frow % mod) % mod;
        qing[ve[x][i]] = (1 - roar + mod) % mod;
    }
}
int ads;
void dfs2(int x,int fa,int ydk)
{
    ydk = (ydk + qing[x]) % mod;
    ads = (ads + ydk) % mod;
    for(int i = 0;i < ve[x].size();i ++)
        if(ve[x][i] != fa)
            dfs2(ve[x][i],x,ydk);
}
int Fa[200005],flag[3005][305],gai,corre,pine;
void angledfs(int x,int fa)
{
    Fa[x] = fa;
    for(int i = 0;i < ve[x].size();i ++)
        if(ve[x][i] != fa)angledfs(ve[x][i],x);
}
int wgle(int x,int qin)
{
    int ps = 0,ans = 1;
    pine += qin;
    for(int i = 0;i < ve[x].size();i ++)
    {
        if(ve[x][i] == Fa[x])continue ;
        int dnf = 0;
        if(!flag[x][ve[x][i]])dnf = 1;
        int chang = wgle(ve[x][i],qin + dnf);
        if(flag[x][ve[x][i]])ans = chang + 1;
        ps += chang;
    }
    if(ve[x].size() == 0 || (ve[x].size() == 1 && ve[x][0] == Fa[x]));
    else gai = gai * (ans - 1) % mod * fpow(ps,mod - 2) % mod;
    return ans;
}
void angle(int x)
{
    if(x > n)
    {
        gai = 1,pine = 0;
        int dddd = wgle(1,0);
        corre += pine * gai % mod;
        corre %= mod;
        return ;
    }
    if(ve[x].size() == 0 || (ve[x].size() == 1 && ve[x][0] == Fa[x]))
    {
        angle(x + 1);
        return ;
    }
    for(int i = 0;i < ve[x].size();i ++)
    {
        if(ve[x][i] == Fa[x])continue ;
        flag[x][ve[x][i]] = flag[ve[x][i]][x] = 1;
        angle(x + 1);
        flag[x][ve[x][i]] = flag[ve[x][i]][x] = 0;
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> id >> T;
    for(int i = 1;i <= 5000;i ++)yu[i] = fpow(i,mod - 2);
    while(T --)
    {
        cin >> n;
        for(int i = 1;i <= n;i ++)ve[i].clear(),ans[i] = qing[i] = 0;
        for(int i = 1,u,v;i < n;i ++)
        {
            cin >> u >> v;
            ve[u].push_back(v),ve[v].push_back(u);
        }
        //cout << "I'm gay.\n";
        if(id <= 7)
        {
        angledfs(1,0);
        angle(1);
        cout << corre << '\n';
        corre = 0;
        continue ;
        }
        dfs(1,0);/*
        for(int i = 1;i <= n;i ++)cout << i << " " << ans[i] << " " << qing[i] << '\n';
        for(int i = 1;i <= n;i ++)cout << gailv[i][1] << " " << gailv[i][2] << " " << gailv[i][3] << " 5849545\n";*/
        ads = 0;
        dfs2(1,0,0);
        cout << ads << '\n';
    }
}
//for(int i = 1;i <= n;i ++)cout << i << " " << ans[i] << " " << qing[i] << '\n';
/*
ran jin le
*/
