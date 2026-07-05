#include <bits/stdc++.h>
using namespace std;
int c,t;

namespace bl
{
    int n,k,flg;
    string s;
    bool check(string x)
    {
        if(x.find(s)==x.npos)return 0;
        int cnt=0;
        for(int l=0;l<x.size();l++)
        {
            for(int r=1;l+r<=x.size();r++)
            {
                if(x.substr(l,r)<s)cnt++;
                if(cnt>k)return 0;
            }
        }
        return cnt==k;
    }
    void Mobius(string x,int len)
    {
        if(flg)return;
        if(x.size()==len)
        {
            if(check(x))
            {
                flg=1;
                cout<<x<<"\n";
            }
            return ;
        }
        Mobius(x+"0",len);
        if(flg)return;
        Mobius(x+"1",len);
    }
    void solve()
    {
        while(t--)
        {
            flg=0;
            cin>>n>>k;
            cin>>s;
            
            if(check(s))cout<<s<<"\n";
            else 
            {
                for(int len=s.size()+1;len<=15;len++)
                {
                    Mobius("",len);
                    if(flg)break;
                }
                if(!flg)cout<<"Impossible\n";
            }
        }

    }

}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    bl::solve();


    return 0;
}