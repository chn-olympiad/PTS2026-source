#include<iostream>
using namespace std;
int a[205],b[10005],flag,n,k,len,cnt,son,f[100005];
string s;
bool check()
{
    cnt=0,son=0;
    for(int i=1;i<=len;i++)
    {
        for(int j=i;j<=len;j++)
        {
            if(b[j]<a[j-i+1])
            {
                cnt+=len-j+1;
                break;
            }
            if(b[j]>a[j-i+1])
            {
                break;
            }
            if(b[j]==a[j-i+1])
            {
                cnt++;
                if(j-i+1==n)
                {
                    cnt--;
                    son=1;
                    break;
                }
            }
        }
    }
    if(son==1&&cnt==k)
    {
        for(int i=1;i<=len;i++)
            cout<<b[i];
        cout<<"\n";
        return 1;
    }
    return 0;
}
bool check1()
{
    cnt=0,son=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=i;j<=n;j++)
        {
            if(a[j]<a[j-i+1])
            {
                cnt+=n-j+1;
                break;
            }
            if(a[j]>a[j-i+1])
            {
                break;
            }
            if(a[j]==a[j-i+1])
            {
                cnt++;
                if(j-i+1==n)
                {
                    cnt--;
                    son=1;
                    break;
                }
            }
        }
    }
    if(son==1&&cnt==k)
    {
        for(int i=1;i<=n;i++)
            cout<<a[i];
        cout<<"\n";
        return 1;
    }
    return 0;
}
void dfs(int k)
{
    if(k>len)
    {
        flag=check();
        return ;
    }
    b[k]=0;
    dfs(k+1);
    if(flag)
        return ;
    b[k]=1;
    dfs(k+1);
    if(flag)
        return ;
    return ;
}
void solve0()
{
    cnt=n*(n+1)/2-1;
    for(int i=1;i<=n;i++)
        b[i]=0;
    f[0]=0;
    for(int i=1;i<=k-cnt;i++)
        f[i]=1e5;
    for(int i=2;i<=k-cnt;i++)
    {
        for(int j=i*(i-1)/2;j<=k-cnt;j++)
        {

            f[j]=min(f[j],f[j-(i*(i-1)/2)]+1);
        }

    }

    //for(int i=1;i<=k-cnt;i++)
        //cout<<f[i]<<" ";
    int minl=100000,nd,pos,lst;
    nd=k-cnt;
    cout<<nd;
    for(int i=0;i*(n-1)<=nd;i++)
    {
        if(minl>i+f[nd-i*(n-1)])
        {
            pos=i;
            minl=i+f[nd-i*(n-1)];
        }
    }
    for(int i=n+1;i<=n+pos;i++)
        b[i]=0;
    nd-=pos*(n-1);
    pos=n+pos+1;
    while(nd)
    {
        b[pos]=1;
        lst=pos;
        pos++;
        while(pos<=n+minl&&f[nd-(pos-lst)*(pos-lst+1)/2]+pos<=n+minl)
        {
            b[pos]=0;
            pos++;
        }
    }
    for(int i=1;i<=n+minl;i++)
        cout<<b[i];
    cout<<"\n";
    return ;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    cin>>c>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        for(int i=1;i<=n;i++)
            a[i]=s[i-1]-'0';
        if(check1())
            continue;
        if(cnt>k)
        {
            cout<<"Impossible\n";
            continue;
        }
        if(c>=4&&c<=6)
        {
            solve0();
            continue;
        }
        len=n;
        flag=0;
        while(!flag)
        {
            dfs(1);
            len++;
            if(len>15)
                break;
        }
        if(flag==0)
            cout<<"Impossible\n";
    }
    return 0;
}
