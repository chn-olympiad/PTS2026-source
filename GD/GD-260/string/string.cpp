#include<bits/stdc++.h>
using namespace std;
const int N=505;
char a[N],ans[N];
string x,y;
bool check(int n,int k,int len)
{
    int tot=(1<<len)-1;
    for(int i=0;i<=tot;i++)
    {
        for(int j=1;j<=len;j++)ans[j]=char(((i>>(j-1))&1)+'0');
        int cnt=0;
        for(int l=1;l<=len;l++)
        {
            y="";
            for(int r=l;r<=len;r++)
            {
                y+=ans[r];
                if(y<x)cnt++;
            }
        }
        if(cnt==k)return true;
    }
    return false;
}
void work(int c)
{
    if(c<=3)
    {
        x="";
        int n,k;
        cin>>n>>k;
        for(int i=1;i<=n;i++)cin>>a[i],x+=a[i];
        for(int i=n+1;i<=15;i++)
        {
            if(check(n,k,i))
            {
                for(int j=1;j<=i;j++)cout<<ans[j];
                cout<<'\n';
                return;
            }
        }
        cout<<"Impossible\n";
    }
/*    else if(c<=6)
    {
        for()
    }*/
    else cout<<"Impossible\n";
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,_;
    cin>>c>>_;
    for(;_;_--)work(c);
    return 0;
}
