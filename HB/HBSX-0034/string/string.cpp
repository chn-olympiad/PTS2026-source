#include <bits/stdc++.h>

using namespace std;

const int N = 205;
int n,k,c;
string s;
inline void solve_A()
{
    string ans;
    for(int lim=s.size();lim<=15;lim++)
    {
        for(int i=0;i<1<<lim;i++)
        {
            string cur;
            for(int j=0;j<lim;j++)cur+=(((i>>j)&1)+'0');
            bool tag=0;
            int tot=0;
            for(int L=0;L<cur.size();L++)
            {
                for(int R=L;R<cur.size();R++)
                {
                    string state;
                    for(int p=L;p<=R;p++)state+=cur[p];
                    if(state==s)tag=1;
                    if(state<s)tot++;
                }
            }
            if(tag&&tot==k){if(ans.empty()||(ans.size()>cur.size()))ans=cur;break;} 
        }
        if(!ans.empty())break;
    }
    if(ans.empty())cout<<"Impossible\n";
    else cout<<ans<<'\n';
}
inline void solve_B()
{
    int ans=n*(n+1)/2-1;
    int len=n;
    string res=s;
    while(ans<=k-(n-1))
    {
        ans+=n-1;
        len++;
        res+='0';
    }
    while(ans<k)
    {
        int d=1;
        while((d+1)*(d+2)/2<=k-ans)d++;
        res+='1';
        for(int i=1;i<=d;i++)res+='0';
        ans+=d*(d+1)/2;
    }
    if(ans!=k)cout<<"Impossible\n";
    else cout<<res<<'\n';
}
inline void solve_C()
{
    int ansa=-1,ansb=-1,ansc=-1;
    for(int a=0;a<=n;a++)
    {
        for(int b=n;b<=2*n;b++)
        {
            for(int c=0;c<=n;c++)
            {
                int tot=(a+b+c+b+c+1)*a/2+b+c-1+(b+c)*(b+c-1)/2;
                if(tot==k&&(ansa==-1||a+b+c<ansa+ansb+ansc))ansa=a,ansb=b,ansc=c;
            }
        }
    }
    if(ansa==-1)cout<<"Impossible\n";
    else
    {
        while(ansa--)cout<<0;
        while(ansb--)cout<<1;
        while(ansc--)cout<<0;
        cout<<'\n';
    }
}
inline void solve()
{
    cin>>n>>k;
    cin>>s;
    if(c<=3)solve_A();
    else if(c<=6)solve_B();
    else solve_C();
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>c>>T;
    while(T--)solve();
    return 0;
}