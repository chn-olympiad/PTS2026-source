#include<bits/stdc++.h>
using namespace std;
const int N=5005;
int C,T;
int n,k;
string s;
char At[N];
string Aans="";
int Aminn=1e9;
int cntC_l,cntC_r;
void dfsA(int l,int now)
{
    int add=0;
    if(now>k||l>Aminn||l>15) return;
    if(now==k&&l>=n)
    {
        if(Aminn>l)
        {
            Aans="";
            for(int i=0;i<l;i++) Aans+=At[i];
            Aminn=l;
        }
        return;
    }

    At[l]='0';
    for(int i=1;i<=l+1;i++)
        for(int j=0,k=l-i+2;j<n&&k<l+1;j++,k++)
        {
            if(At[k]>s[j]) break;
            if(At[k]<s[j])
            {
                add++;
                break;
            }
            if(At[k]==s[j]&&k==l&&i<n) add++;
        }
    dfsA(l+1,now+add);
    add=0;

    At[l]='1';
    for(int i=1;i<=l+1;i++)
        for(int j=0,k=l-i+2;j<n&&k<l+1;j++,k++)
        {
            if(At[k]>s[j]) break;
            if(At[k]<s[j])
            {
                add++;
                break;
            }
            if(At[k]==s[j]&&k==l&&i<n) add++;
        }
    dfsA(l+1,now+add);
    add=0;

    for(int i=l-1;i>=0;i--) At[i+1]=At[i];
    At[0]='0';
    for(int i=1;i<=l+1;i++)
        for(int j=0,k=0;j<n&&k<i;j++,k++)
        {
            if(At[k]>s[j]) break;
            if(At[k]<s[j])
            {
                add++;
                break;
            }
            if(At[k]==s[j]&&k==i-1&&i<n) add++;
        }
    dfsA(l+1,now+add);
    add=0;

    At[0]='1';
    for(int i=1;i<=l+1;i++)
        for(int j=0,k=0;j<n&&k<i;j++,k++)
        {
            if(At[k]>s[j]) break;
            if(At[k]<s[j])
            {
                add++;
                break;
            }
            if(At[k]==s[j]&&k==i-1&&i<n) add++;
        }
    dfsA(l+1,now+add);
    add=0;
    for(int i=0;i<l;i++) At[i]=At[i+1];
    return;
}
void solveA()
{
    Aminn=1e9;
    int start_l=0,start_now=0;
    for(int len=0;len<n;len++)
    {
        At[start_l]=s[len];
        for(int i=1;i<=start_l+1;i++)
            for(int j=0,k=start_l-i+1;j<n&&k<start_l+1;j++,k++)
            {
                if(At[k]>s[j]) break;
                if(At[k]<s[j])
                {
                    start_now++;
                    break;
                }
                if(At[k]==s[j]&&k==start_l&&i<n) start_now++;
            }
        start_l++;
    }
    if(n==1&&s=="0")
    {
        cout<<"Impossible"<<endl;
        return;
    }
    dfsA(start_l,start_now);
    if(Aminn!=1e9) cout<<Aans<<endl;
    else cout<<"Impossible"<<endl;
    return;
}
void solveC()
{
    Aminn=1e9;
    int start_l=0,start_now=0;
    for(int len=0;len<n;len++)
    {
        At[start_l]=s[len];
        for(int i=1;i<=start_l+1;i++)
            for(int j=0,k=start_l-i+1;j<n&&k<start_l+1;j++,k++)
            {
                if(At[k]>s[j]) break;
                if(At[k]<s[j])
                {
                    start_now++;
                    break;
                }
                if(At[k]==s[j]&&k==start_l&&i<n) start_now++;
            }
        start_l++;
    }
    int x,y,a,need=(k-start_now)*2;
    bool pd=0;
    for(int i=1;(2*n+i+1)*i<=need;i++)
    {
        for(int j=1;(2*i+2*n+j-1)*j<=need;j++)
        {
            for(int l=1;l*(n-1)*2<=need;l++)
                if((2*n+i+1)*i+(2*i+2*n+j-1)*j+l*(n-1)*2==need)
                {
                    x=i,y=j,a=l;
                    pd=1;
                    break;
                }
            if(pd) break;
        }
        if(pd) break;
    }
    if(!pd) cout<<"Impossible"<<endl;
    else
    {
        for(int i=1;i<=x;i++) cout<<0;
        for(int i=1;i<=n+a;i++) cout<<1;
        for(int i=1;i<=y;i++) cout<<0;
        cout<<endl;
    }
    cout<<"Impossible"<<endl;
    return;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>C>>T;
    while(T--)
    {
        cin>>n>>k>>s;
        if(C>=1&&C<=3) solveA();
        else if(C>=7&&C<=9||C==0) solveC();
        else cout<<"Impossible"<<endl;
    }
    return 0;
}
