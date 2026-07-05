#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
const int N=200;
string s;
int check(string t)
{
    int cnt=0,flag=0,tl=(int)t.size(),sl=(int)s.size();
    for(int i=0;i<tl;i++)
    {
        int tag=0;
        for(int j=i;j<tl;j++)
        {
            if(j-i+1<=sl)
            {
                if(t[j]>s[j-i]&&tag==0)break;
                if(t[j]<s[j-i])tag=1;
            }
            if(tag||j-i+1<sl)cnt++;
            if(j-i+1==sl&&tag==0)
            {
                flag=1;
                break;
            }
        }
    }
    if(!flag)cnt=-1;
    return cnt;
}
void run()
{
    int n,k;
    cin>>n>>k>>s;
    if(n<=15)
    {
        for(int len=1;len<=15;len++)
        {
            for(int i=0;i<(1<<len);i++)
            {
                string t="";
                for(int j=0;j<len;j++)
                {
                    if(i&(1<<j))t=t+"1";
                    else t=t+"0";
                }
                if(check(t)==k)
                {
                    cout<<t<<endl;
                    return;
                }
            }
        }
        cout<<"Impossible\n";
        return;
    }
    int p=0;
    for(char c:s)p=p|(c-'0');
    if(!p)
    {
        int len=s.size(),cnt=len*(len+1)/2-1;
        if(len==1)
        {
            cout<<"Impossible\n";
            return;
        }
        string ans=s;
        while(k-cnt>=len-1)
        {
            ans=ans+"0";
            cnt+=len-1;
        }
        while(cnt<k)
        {
            ans=ans+"1";
            int f=0;
            for(int i=1;i<=n;i++)
            {
                if(i*(i+1)/2<=k-cnt)f=i;
            }
            cnt+=f*(f+1)/2;
            while(f)ans=ans+"0";
        }
        cout<<ans<<endl;
        return;
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(NULL);cout.tie(NULL);
    int c,t;
    cin>>c>>t;
    while(t--)run();
    return 0;
}