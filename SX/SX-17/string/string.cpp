#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=205;
int c,T;
int n,K;
string s,t;

namespace sub1
{
    bool issub(string s,string t)
    {
        for(int i=0;i<=t.size()-s.size();i++)
        {
            if(t.substr(i,s.size())==s) return 1;
        }
        return 0;
    }
    void main()
    {
        cin>>n>>K>>s;
        for(int len=n;len<=15;len++)
        {
            t.resize(len);
            for(int i=0;i<(1<<len);i++)
            {
                for(int j=0;j<len;j++)
                {
                    if((i>>j)&1) t[j]='1';
                    else t[j]='0';
                }
                if(!issub(s,t)) continue;
                int cnt=0;
                for(int j=1;j<=t.size();j++)
                {
                    for(int k=0;k+j<=t.size();k++)
                    {
                        if(t.substr(k,j)<s) cnt++;
                    }
                }
                if(cnt==K)
                {
                    cout<<t<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>c>>T;
    while(T--) sub1::main();
}