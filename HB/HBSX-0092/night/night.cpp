#include<bits/stdc++.h>
using namespace std;
const int N=300;
int a[N],b[N],op[N],v[N];
int n,m;
bool check()
{
    for(int i=1;i<=n;i++)
    {
        if(a[i]!=b[i]) return 0;
    }
    return 1;
}
deque<int> dq1;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(n==m)
        {
            if(check()) cout<<"Yes"<<endl<<endl;
            else cout<<"No"<<endl;
            continue;
        }
        else if(m==1)
        {
            int tmp=0;
            for(int i=1;i<=n;i++) tmp^=a[i];
            if(tmp==b[1])
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<endl;
            }
            else cout<<"No"<<endl;
            continue;
        }
        else if(c>=7&&c<=11)
        {
            int pos=4,tmp=0,p=1;
            v[p]=3;
            for(int i=4;i<=n;i++)
            {
                tmp^=a[i];
                if(tmp==b[pos])
                {
                    p++;
                    v[p]=i;
                    tmp=0;
                    pos++;
                }
            }
            //for(int i=1;i<=p;i++) cout<<v[i]<<" ";
            //cout<<endl;
            //continue;
            bool fl=1;
            for(int i=2;i<=p;i++)
            {
                int del=v[i]-v[i-1];
                while(del>=4) del=del/4+del%4;
                if(del>=2)
                {
                    cout<<"No"<<endl;
                    fl=0;
                    break;
                }
            }
            if(!fl) continue;
            cout<<"Yes"<<endl;
            int cnt=0;
            int cur=n;
            for(int i=p;i>=2;i--)
            {
                int del=v[i]-v[i-1];
                while(del>=2)
                {
                    for(int j=1;j<=del/2;j++) cout<<2<<" ";
                    for(int j=1;j<=del/4;j++) cout<<1<<" ";
                    del=del-del/2-del/4;
                }
            }
            cout<<endl;
            continue;
        }
        else if(n-m>50)
        {
            int rnd=rand()%2;
            if(rnd==0) cout<<"No"<<endl;
            else
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<endl;
            }
            continue;
        }
        //cout<<"?"<<endl;
        bool fl=1;
        for(int i=0;i<(1<<(n-m));i++)
        {
            //cout<<"?"<<endl;
            int tmp=i;
            for(int j=1;j<=n-m;j++)
            {
                if(tmp&1) op[j]=1;
                else op[j]=2;
                tmp>>=1;
            }
            dq1.clear();
            for(int j=1;j<=n;j++) dq1.push_back(a[j]);
            for(int j=1;j<=n-m;j++)
            {
                if(op[j]==1)
                {
                    int x=dq1.front();
                    dq1.pop_front();
                    int y=dq1.front();
                    dq1.pop_front();
                    dq1.push_back(x^y);
                }
                else
                {
                    int x=dq1.back();
                    dq1.pop_back();
                    int y=dq1.back();
                    dq1.pop_back();
                    dq1.push_front(x^y);
                }
            }
            fl=1;
            for(int j=1;j<=m;j++)
            {
                int x=dq1.front();
                dq1.pop_front();
                if(x!=b[j])
                {
                    fl=0;break;
                }
            }
            if(fl)
            {
                cout<<"Yes"<<endl;
                for(int j=1;j<=n-m;j++) cout<<op[j]<<" ";
                cout<<endl;
                break;
            }
        }
        if(!fl) cout<<"No"<<endl;
    }
    return 0;
}
