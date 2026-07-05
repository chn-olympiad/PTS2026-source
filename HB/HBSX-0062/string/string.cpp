#include <bits/stdc++.h>
using namespace std;
// void solve0()
// {
    
// }
// void solve1()
// {

// }
void bl()
{
    int n,k;
    cin>>n>>k;
    string s;
    cin>>s;
    int sum=0;
    for(int i=0;i<s.size();i++)
    {
        string t;
        for(int j=i;j<s.size();j++)
        {
            t+=s[j];
            if(t<s)
            {
                sum++;
            }
        }
    }
    queue<pair<string,int>> q;
    q.push({s,sum});
    while(!q.empty())
    {
        string t=q.front().first;
        int tot=q.front().second;
        q.pop();
        if(t.size()>15) continue;
        if(tot==k)
        {
            cout<<t<<'\n';
            return;
        }
        int cnt=tot;
        string add;
        if("1"<s) cnt++;
        for(int i=t.size()-1;i>=0;i--)
        {
            add=t[i]+add;
            if(add+'1'<s)
            {
                cnt++;
            }
        }
        if(cnt<=k)
        {
            q.push({t+'1',cnt});
        }
        add.clear();
        cnt=tot;
        if("0"<s) cnt++;
        for(int i=t.size()-1;i>=0;i--)
        {
            add=t[i]+add;
            if(add+'0'<s)
            {
                cnt++;
            }
        }
        if(cnt<=k)
        {
            q.push({t+'0',cnt});
        }
        add.clear();
        cnt=tot;
        if("0"<s) cnt++;
        for(int i=t.size()-1;i>=0;i--)
        {
            add=t[i]+add;
            if('0'+add<s)
            {
                cnt++;
            }
        }
        if(cnt<=k)
        {
            q.push({'0'+t,cnt});
        }
        add.clear();
        cnt=tot;
        if("1"<s) cnt++;
        for(int i=t.size()-1;i>=0;i--)
        {
            add=t[i]+add;
            if('1'+add<s)
            {
                cnt++;
            }
        }
        if(cnt<=k)
        {
            q.push({'1'+t,cnt});
        }
        add.clear();
    }
    cout<<"Impossible\n";
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--)
    {
        bl();
        // if(c>=1&&c<=3)
        // {
        //     bl();
        // }
        // if(c>=4&&c<=6)
        // {
        //     solve0();
        // }
        // if(c>=7&&c<=9)
        // {
        //     solve1();
        // }
    }
}