#include<bits/stdc++.h>
using namespace std;
int a[106],b[106];
bool pi(int qi,int n)
{
    for(int i=1,j=qi;i<=n;i++,j++) if(a[i]!=b[j]) return 0;
    return 1;
}
void solve()
{
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    for(int i=1;i<=n;i++) a[i]=s[i-1]-'0';
    for(int ii=n;ii<=15;ii++)
        for(int i=0;i<(1<<ii);i++)
        {
            for(int j=1;j<=ii;j++) b[j]=(i>>j-1)&1;
            int pd=0;
            for(int j=1;j+n-1<=ii;j++) pd|=pi(j,n);
            if(pd)
            {
                int js=0;
                for(int j=1;j<=ii&&js<=k;j++)
                {
                    string t;
                    for(int l=j;l<=ii&&js<=k;l++)
                    {
                        t+=(char)(b[l]+'0');
                        if(t<s) js++;
                    }
                }
                //if(ii==4&&b[1]==0&&b[2]==1&&b[3]==0&&b[4]==1) cout<<js<<endl;
                if(js==k)
                {
                    for(int j=1;j<=ii;j++) cout<<b[j];
                    cout<<'\n';
                    return;
                }
            }
        }
    cout<<"Impossible\n";
}
void solveq0()
{
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    int js=n*(n-1)/2+n-1;
    if(js>k)
    {
        cout<<"Impossible\n";
        return;
    }
    for(int i=1;i<=n;i++) cout<<'0';
    int zeng=n-1;
    k-=js;
    while(k)
    {
        if(zeng>k)
        {
            cout<<'1';
            zeng=1;
        }
        else
        {
            cout<<'0';
            k-=zeng,zeng=min(zeng+1,n-1);
        }
    }
    cout<<'\n';
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    int c,t;
    cin>>c>>t;
    if(c<=3)
    {
        while(t--) solve();
        return 0;
    }
    while(t--) solveq0();
    return 0;
}