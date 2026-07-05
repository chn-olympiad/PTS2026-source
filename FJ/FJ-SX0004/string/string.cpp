#include<bits/stdc++.h>
#define ll long long
#define all(x) x.begin(),x.end()
#define sz(x) ((int)x.size())
#define pb emplace_back
using namespace std;
int n,k;
string s;
namespace sub1{
    int m=15;
    bool ck(string &p)
    {
        int m=sz(p),ans=0;
        bool fl=0;
        for(int i=0;i<m;i++)
        {
            bool fl1=0;
            for(int j=i;j<m;j++)
            {
                if(fl1) ans++;
                else{
                    if(s[j-i]>p[j])
                    {
                        fl1=1;
                        ans++;
                    }
                    else{
                        if(s[j-i]==p[j])
                        {
                            if(j-i<n-1) ans++;
                            else 
                            {
                                fl=1;
                                break;
                            }
                        }
                        else break;
                    }
                }
            }
        }
        return fl&&(ans==k);
    }
    void solve()
    {
        cin>>n>>k>>s;
        string ans;
        bool fl=0;
        for(int len=n;len<=m;len++)
        {
            for(int i=0;i<(1<<len);i++)
            {
                string p;
                for(int j=0;j<len;j++)
                {
                    if(i>>j&1) p+='1';
                    else p+='0';
                }
                if(ck(p))
                {
                    ans=p;
                    fl=1;
                    break;
                }
            }
            if(fl) break;
        }
        if(!fl) cout<<"Impossible\n";
        else cout<<ans<<"\n";
    }
}
namespace sub2{
    int ans[2010],pre[2010];
    void calc(int k,int n)
    {
        if(k>=n-1) ans[k]=ans[k-(n-1)]+1,pre[k]=0;
        else ans[k]=1e9;
        int sum=0;
        for(int i=1;i<n;i++)
        {
            sum+=i;
            if(sum>k) break;
            if(1+i+ans[k-sum]<ans[k])
            {
                ans[k]=i+1+ans[k-sum];
                pre[k]=i;
            }
        }
    }
    void solve()
    {
        cin>>n>>k>>s;
        int sum=n*(n+1)/2-1;
        if(n==1||k<sum) cout<<"Impossible\n";
        else{
            k-=sum;
            for(int i=1;i<=k;i++) calc(i,n);
            string ans=s;
            while(k)
            {
                if(pre[k]==0) k-=n-1,ans+='0';
                else{
                    ans+='1';
                    int sum=0;
                    for(int i=1;i<=pre[k];i++) ans+='0',sum+=i;
                    k-=sum;
                }
            }
            cout<<ans<<"\n";
        }
    }
}
namespace sub3{
    const int N=55,K=2010,inf=1e9;
    void solve()
    {
        cin>>n>>k>>s;
        int sum=n*(n+1)/2-1;
        if(sum>k)
        {
            cout<<"Impossible\n";
            return;
        }
        int ans=inf,a,b,c;
        for(int i=n;i<=n+k;i++)
        {
            int nw=sum+(i-n)*(n-1);
            if(nw>k) break;
            for(int j=0;j<=k;j++)
            {
                int sums=nw+(2*n-1+j)*j/2;
                if(sums>k) break;
                for(int p=0;p<=k;p++)
                {
                    int ss=sums+(i+j+1+i+j+p)*p/2;
                    if(i+j+p>=ans) break;
                    if(ss>k) break;
                    if(ss==k)
                    {
                        if(i+j+p<ans)
                        {
                            ans=i+j+p;
                            a=i,b=j,c=p;
                        }
                    }
                }
            }
        }
        if(ans>inf/2)
        {
            cout<<"Impossible\n";
        }
        else{
            string ans;
            for(int i=1;i<=c;i++) ans+='0';
            for(int i=1;i<=a;i++) ans+='1';
            for(int i=1;i<=b;i++) ans+='0';
            cout<<ans<<"\n";
        }
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        if(c<=3) sub1::solve();
        else if(c<=6) sub2::solve();
        else if(c<=9) sub3::solve();
    }
    return 0;
}