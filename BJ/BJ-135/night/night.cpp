#include<bits/stdc++.h>
#define faster ios::sync_with_stdio(0),cin.tie(0),cout.tie(0) 
#define LL long long
using namespace std;
const int N=1e3+5;
int C,T,n,m,a[N],b[N],rst[N],ans,flag;
deque<int> dq;
bool check(int a,int b)
{
    int cnt=0;
    while(a+b>=2)
    {
        int t=a/2;
        a%=2;
        b+=t;
        t=b/2;
        b%=2;
        a+=t;
        cnt++;
        if(cnt>100)return 0;
    }
    return 1;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    faster;
    cin >> C >> T;
    while(T--)
    {
        cin >> n >> m;
        flag=0;
        for(int i=1;i<=n;i++)
        {
            cin >> a[i];
        }
        for(int i=1;i<=m;i++)
        {
            cin >> b[i];
        }
        if(n<=16)
        {
            int len=n-m;
            for(int sta=0;sta<(1<<len);sta++)
            {
                for(int i=1;i<=n;i++)dq.push_back(a[i]);
                for(int i=0;i<len;i++)
                {
                    if(!(sta&(1<<i)))
                    {
                        int u,v;
                        u=dq.front();
                        dq.pop_front();
                        v=dq.front();
                        dq.pop_front();
                        dq.push_back(u^v);
                    }
                    else
                    {
                        int u,v;
                        u=dq.back();
                        dq.pop_back();
                        v=dq.back();
                        dq.pop_back();
                        dq.push_front(u^v);
                    }
                }
                int p=0,ret=1;
                while(dq.size())
                {
                    rst[++p]=dq.front();
                    if(rst[p]!=b[p])ret=0;
                    dq.pop_front();
                }
                if(ret)
                {
                    flag=1;ans=sta;
                }
            }
            if(flag)
            {
                cout << "Yes\n";
                for(int i=0;i<n-m;i++)
                {
                    cout << bool(ans&(1<<i))+1 <<' ';
                }
                cout << '\n';
            }
            else
            {
                cout << "No\n";
            }
        }
        else if(m==1)
        {
            int xor_sum=0;
            for(int i=1;i<=n;i++)
            {
                xor_sum^=a[i];
            }
            if(xor_sum==b[1])
            {
                cout << "Yes\n";
                for(int i=1;i<=n-1;i++)cout << 1 <<' ';
                cout << '\n';
            }
            else
            {
                cout << "No\n";
            }
        }
        else if(m==2) 
        {
            int xor_sum=0;
            for(int i=1;i<=n;i++)
            {
                xor_sum^=a[i];
            }
            if(xor_sum!=(b[1]^b[2]))
            {
                cout << "No\n";
                continue;
            }
            for(int i=1;i<=n;i++)
            {
                int xor_sum=0;
                for(int j=i;j<=n;j++)
                {
                    xor_sum^=a[j];
                    if((b[2]==xor_sum||b[1]==xor_sum)&&check(i-1,n-j))
                    {
                        flag=1;
                    }
                }
            }
            if(flag)
            {
                cout << "Yes\n";
                for(int i=1;i<=n-2;i++)cout << 1 <<' ';
                cout << '\n';
            }
            else
            {
                cout << "No\n";
            }
        }
    }
    return 0;
}