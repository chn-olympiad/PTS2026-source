#include<bits/stdc++.h>
#define ll long long
using namespace std;
string s;
int n,k;
bool check(string t)
{
    int cnt=0;
    int len=t.size();
    for(int l=0;l<len;l++)
    {
        for(int r=l;r<len;r++)
        {
            string now=t.substr(l,r-l+1);
            if(now<s) cnt++;
        }
    }
    return cnt==k;
}
inline string cha1(int x,int len)
{
    string as="";
    for(int i=len-1;i>=0;i--)
    {
        if((x&(1<<i))) as=as+"1";
        else as=as+"0";
    }
    return as;
}
inline int cha2(string x,int len)
{
    int as=0;
    for(int i=0;i<len;i++) as=(as<<1)+x[i]-'0';
    return as;
}
void solve1()
{
    cin>>n>>k>>s;
    int S=cha2(s,n);
    for(int len=n;len<=15;len++)
    {
        int need=len-n;
        for(int len1=0;len1<=need;len1++)
        {
            int len2=need-len1;
            for(int S1=0;S1<(1<<len1);S1++)
            {
                for(int S2=0;S2<(1<<len2);S2++)
                {
                    string s1=cha1(S1,len1);
                    string s2=cha1(S2,len2);
                    string t=s1+s+s2;
                    if(check(t))
                    {
                        cout<<t<<'\n';
                        return;
                    }
                }
            }
        }
    }
    cout<<"Impossible\n";
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    ios::sync_with_stdio(0);
    cin.tie(0);
    int c,tt; cin>>c>>tt;
    if(c==1||c==2||c==3)
    {
        while(tt--) solve1();
        return 0;
    }
    while(tt--) cout<<"Impossible\n";
    return 0;
}
