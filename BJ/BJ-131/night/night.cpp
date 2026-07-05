#include<bits/stdc++.h>
using namespace std;
const int maxn=1005;
int c,t;
int n,m;
int a[maxn],b[maxn];
int q[maxn],head=501,tail=500;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        int s1=0,s2=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            cin>>a[i],s1^=a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i],s2^=b[i];
        if(s1!=s2)
        {
            //cout<<s1<<" "<<s2<<"\n";
            cout<<"No\n";
            continue;
        }
        if(c<=2)
        {
            bool v=0;
            if(n==m)
            {
                bool f=1;
                for(int i=1;i<=n;i++)
                    if(a[i]!=b[i])
                    {
                        f=0;
                        break;
                    }
                if(f) cout<<"Yes\n\n";
                continue;
            }
            for(int i=0;i<(1<<(n-m));i++)
            {
                head=501,tail=500;
                for(int j=1;j<=n;j++)
                    q[++tail]=a[j];
                for(int j=1;j<=n-m;j++)
                {
                    if((1<<(j-1))&i)
                    {
                        int x=q[tail--];
                        int y=q[tail--];
                        q[--head]=(x^y);
                    }
                    else
                    {
                        int x=q[head++];
                        int y=q[head++];
                        q[++tail]=(x^y);
                    }
                }
                bool f1=1;
                for(int j=1;j<=m;j++)
                    if(q[j+head-1]!=b[j])
                    {
                        f1=0;
                        break;
                    }
                if(f1)
                {
                    cout<<"Yes\n";
                    for(int j=1;j<=n-m;j++)
                    {
                        if((1<<(j-1))&i) cout<<2<<" ";
                        else cout<<1<<" ";
                    }
                    cout<<"\n";
                    v=1;
                    break;
                }
            }
            if(v!=1) cout<<"No\n";
        }
        else
        {
            cout<<"Yes"<<"\n";
            for(int i=1;i<=n-m;i++)
                cout<<1<<" ";
            cout<<"\n";
        }
    }
    return 0;
}
/*
7 2
3 4 1 5 6 0 5
3 3
*/
