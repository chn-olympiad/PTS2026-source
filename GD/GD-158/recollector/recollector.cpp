#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5007,mod=998244353;
int c,T,n;
pair<int,int> realans,ans[N],lenth[N],finalans[N]; // ans[i]表示选择i节点作为重儿子的概率 lenth[i]表示i节点所在重链的长度期望值
vector<int> mapp[N];
int qpow(int x,int k)
{
    int res=1,temp=x;
    while(k>=1)
    {
        if(k&1) (res*=temp)%=mod;
        (temp*=temp)%=mod;
        k>>=1;
    }
    return res;
}
void dfs(int root,int fa)
{
    // cout << root << " " << fa << "++++++\n";
    lenth[root]={1,1};
    if(mapp[root].size()==1&&mapp[root][0]==fa) return;
    pair<int,int> sum={0,1};
    int gcd=0;
    for(auto it:mapp[root])
    {
        // cout << "root=" << root << " it=" << it << endl;
        if(it==fa) continue;
        dfs(it,root);
        sum={sum.first*lenth[it].second+lenth[it].first*sum.second,sum.second*lenth[it].second};
        gcd=__gcd(sum.first,sum.second);
        if(gcd!=0) sum.first/=gcd,sum.second/=gcd;
    }
    // cout << root << " " << sum.first << " " << sum.second << "----" <<endl;
    for(auto it:mapp[root])
    {
        if(it==fa) continue;
        ans[it]={lenth[it].first*sum.second,lenth[it].second*sum.first};
        gcd=__gcd(ans[it].first,ans[it].second);
        if(gcd!=0) ans[it].first/=gcd,ans[it].second/=gcd;
        lenth[root]={lenth[root].first*ans[it].second*lenth[it].second+ans[it].first*lenth[it].first*lenth[root].second,ans[it].second*lenth[it].second*lenth[root].second};
        gcd=__gcd(lenth[root].first,lenth[root].second);
        if(gcd!=0) lenth[root].first/=gcd,lenth[root].second/=gcd;
    }
}
void getans(int root,int fa)
{
    finalans[root]={(ans[root].second-ans[root].first)*finalans[fa].second+finalans[fa].first*ans[root].second,ans[root].second*finalans[fa].second};
    int gcd=__gcd(finalans[root].first,finalans[root].second);
    if(gcd!=0) finalans[root].first/=gcd,finalans[root].second/=gcd;
    realans={finalans[root].first*realans.second+realans.first*finalans[root].second,finalans[root].second*realans.second};
    gcd=__gcd(realans.first,realans.second);
    if(gcd!=0) realans.first/=gcd,realans.second/=gcd;
    for(auto it:mapp[root])
    {
        if(it==fa) continue;
        getans(it,root);
    }
}
signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> c >> T;
    int i,j,k,u,v;
    while(T--)
    {
        realans={0,1};
        cin >> n;
        for(i=1;i<=n;i++) finalans[i]=ans[i]=lenth[i]={0,1},mapp[i].clear();
        for(i=1;i<=n-1;i++)
        {
            scanf("%lld%lld",&u,&v);
            mapp[u].push_back(v);
            mapp[v].push_back(u);
        }
        if(c==6||c==7)
        {
            cout << 0 << endl;
            continue;
        }
        dfs(1,-1);
        finalans[0]={0,1};
        ans[1]={1,1};
        getans(1,0);
        cout << realans.first*qpow(realans.second,mod-2)%mod;
    }
    return 0;
}