#include <bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
string brute(string x)
{
    queue <string> q;
    q.push(x);
    while(!q.empty())
    {
        string f=q.front();
        q.pop();
        int cnt=0;
        for(int i=0;i<f.size();i++)
            for(int j=i+1;j<=f.size();j++)
                if(f.substr(i,j-i)<x)
                    cnt++;
        if(cnt==k) return f;
        else if(cnt<k)
        {
            q.push("0"+f);
            q.push("1"+f);
            q.push(f+"0");
            q.push(f+"1");
        }
    }
    return "Impossible";
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>k;
        cin>>s;
        if(s=="0")
        {
            cout<<"Impossible\n";
            continue;
        }
        if(c<=3)
        {
            cout<<brute(s)<<"\n";
        }
        else if(c>=4&&c<=6)
        {
            if(s=="0")
            {
                cout<<"Impossible\n";
                continue;
            }
            for(int i=1;i<n;i++)
                k-=(n-(i-1));
            if(k<0)
            {
                cout<<"Impossible\n";
                continue;
            }
            else
            {
                while(k>=n-1)
                    s+="0",k-=n-1;
                int l=n-2;
                while(k>0)
                {
                    if(k==0) break;
                    l++;
                    if(k<l) l=1,s+="1";
                    k-=l,s+="0";
                }
                if(k<0) cout<<"Impossible\n";
                else cout<<s<<'\n';
            }
        }

    }
    return 0;
}
