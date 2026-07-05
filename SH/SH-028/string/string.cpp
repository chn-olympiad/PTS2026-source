#include<bits/stdc++.h>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=10005;
int cid,_,n,k,ansflg,f[N],lst[N],h[N],a[N];
string s,t,ans;
void dfs(int u,int len)
{
    if(ansflg) return;
    if(u==len+1)
    {
        bool flg=0;
        for(int i=1;i<=len-n+1;i++)
        {
            bool f=0;
            for(int j=i;j<=i+n-1;j++)
            {
                if(s[j-i+1]!=t[j])
                {
                    f=1;
                    break;
                }
            }
            if(!f)
            {
                flg=1;
                break;
            }
        }
        if(!flg) return;
        int cnt=0;
        for(int i=1;i<=len;i++)
        {
            int flg=0;
            for(int j=i;j<=len;j++)
            {
                if(j-i+1<=n)
                {
                    if(s[j-i+1]==t[j])
                    {
                        if(j-i+1<n) cnt++;
                        else break;
                    }
                    else if(s[j-i+1]<t[j]) break;
                    else
                    {
                        cnt+=len-j+1;
                        break;
                    }
                }
                else break;
            }
            if(cnt>k) break;
        }
        if(cnt==k)
        {
            ansflg=1;
            for(int i=1;i<=len;i++) ans[i]=t[i];
        }
        return;
    }
    t[u]='0';
    dfs(u+1,len);
    t[u]='1';
    dfs(u+1,len);
    return;
}
void solveBF()
{
    for(int len=n;len<=15;len++)
    {
        dfs(1,len);
        if(ansflg)
        {
            for(int j=1;j<=len;j++) cout<<ans[j];
            cout<<'\n';
            return;
        }
    }
    cout<<"Impossible\n";
    return;
}
void solve1()
{
    if(n==1)
    {
        if(k==0) cout<<0<<'\n';
        else cout<<"Impossible\n";
        return;
    }
    int lmt=0,m=0;
    for(int i=1;i<=N-5;i++)
    {
        h[i]=h[i-1]+min(i,n-1);
        if(h[i]>k)
        {
            if(lmt==0) lmt=i-1;
        }
    }
    if(k<h[n])
    {
        cout<<"Impossible\n";
        return;
    }
    memset(f,0x3f,sizeof(f));
    for(int i=n;i<=N-5;i++)
    {
        if(h[i]<=k) f[h[i]]=i,lst[h[i]]=i;
    }
    for(int i=h[1];i<=k;i++)
    {
        for(int j=1;j<=lmt;j++)
        {
            if(i<h[j]) break;
            if(f[i-h[j]]+j+1<f[i])
            {
                f[i]=f[i-h[j]]+j+1;
                lst[i]=j;
            }
        }
    }
    int cur=k;
    while(cur>0)
    {
        for(int i=1;i<=lst[cur];i++) a[++m]=0;
        cur-=h[lst[cur]];
        if(cur>0) a[++m]=1;
    }
    for(int i=1;i<=m;i++) cout<<a[i];
    cout<<'\n';
    return;
}
void solve()
{
    ansflg=0;
    cin>>n>>k>>s;
    s=" "+s;
    if(cid<=3) solveBF();
    else solve1();
    return;
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>cid>>_;
    while(_--) solve();
    return 0;
}
//g++ string.cpp -o string -std=gnu++14 -O2 -static -Wall && ./string
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/