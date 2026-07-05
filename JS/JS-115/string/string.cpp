#include<bits/stdc++.h>
using namespace std;
//const int maxn=;
#define int long long
int C,T;
int n,k;
string s;
int val[]={0,1,3,6,10,15,21,28,36,45,55,66,78,91};
int js(int x)
{
    int cnt=0;
    for(int i=13;i>=1;i--)
    {
        if(x<val[i]) continue;
        int sss=x/val[i];
        cnt+=sss*(i+1);
        x-=sss*val[i];
    }
    return cnt;
}
void pt(int x)
{
    for(int i=13;i>=1;i--)
    {
        if(x<val[i]) continue;
        int sss=x/val[i];
        for(int j=1;j<=sss;j++)
        {
            cout<<1;
            for(int k=1;k<=i;k++) cout<<0;
        }
        x-=sss*val[i];
    }
    return;
}
signed main()
{
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k;
        cin>>s;
        int sum=n*(n+1)/2-1;
        if(sum>k)
        {
            cout<<"Impossible"<<'\n';
            continue;
        }
        if(s=="0"&&k!=0)
        {
            cout<<"Impossible"<<'\n';
            continue;
        }
        if(k==sum)
        {
            cout<<s<<'\n';
            continue;
        }
        if(C>=4&&C<=6)
        {
            int sub=k-sum;
            int add=sub/(n-1);
            if(add*(n-1)==sub)
            {
                for(int i=1;i<=n+add;i++) cout<<0;
                cout<<'\n';
                continue;
            }
            for(int i=1;i<=n+add-1;i++) cout<<0;
            sub-=(add-1)*(n-1);
            int s1=sub,s2=sub-n+1;
            int a1=js(s1),a2=js(s2)+1;
            //cout<<'\n'<<s1<<' '<<s2<<' '<<a1<<' '<<a2<<'\n';
            if(a1<a2)
            {
                pt(s1);
            }
            else
            {
                cout<<0;
                pt(s2);
            }
            cout<<'\n';
            continue;
        }

    }
    return 0;
}
