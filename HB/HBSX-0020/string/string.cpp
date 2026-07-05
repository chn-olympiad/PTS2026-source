#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,tt,nowb;
string str,ans,now;
bool isf;
bool calc(string s)
{
    bool flg=0;
    int cnt=0;
    now="";
    for(int i = 0; i < s.size(); i++)
    {
        now="";
        for(int j = i; j < s.size(); j++)
        {
            now+=s[j];
            if(now==str) flg=1;
            if(now<str) cnt++;
            if(cnt>k) return 0;
        }
    }
    return (cnt==k)&&flg;
}
bool cmp(string s,string t)
{
    return s.size()>t.size();
}
void dfs(string s)
{
    if(calc(s))
    {
        if(cmp(ans,s)) ans=s;
        nowb=min(nowb,(int)s.size());
        return;
    }
    if(s.size()>=nowb) return;
    dfs(s+'0');
    if(s.size()>=nowb) return;
    dfs(s+'1');
    return;
}
void sol1()
{
    while(t--)
    {
        cin>>n>>k>>str;
        ans="321654987651654654351";
        nowb=15;
        dfs("");
        if(ans=="321654987651654654351") cout<<"Impossible\n";
        else cout<<ans<<'\n';
    }
}
string trsol(int x)
{
    string ret="";
    k=tt;
    k-=(n*(n+1)/2-1);
    ret+=str;
    while(k>=x*(n-1))
    {
        k-=(n-1);
        ret+='0';
    }
    while(k)
    {
        ret+="1";
        for(int i = 1;; i++)
        {
            if(k<i) break;
            k-=i;
            ret+="0";
        }
    }
    return ret;
}
void sol2()
{
    while(t--)
    {
        cin>>n>>k>>str;
        tt=k;
        if((n*(n+1)/2-1)>k||str=="0")
        {
            cout<<"Impossible\n";
            continue;
        }
        isf=0;
        for(int i = 1; i <= n; i++)
        {
            now=trsol(i);
            if(isf==0)
            {
                ans=now;
                isf=1;
            }
            else if(cmp(ans,now)) ans=now;
        }
        cout<<ans<<'\n';
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    if(c<=3||c>6) sol1();
    else if(c<=6) sol2();
}