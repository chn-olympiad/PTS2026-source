#include <bits/stdc++.h>
using namespace std;
int n,k;
string s;//初始01串
string ans;//答案01串
bool check()
{
    bool flag=false;//在ans中是否存在s串
    for(int i=0;i<ans.size()-n+1;i++)
    {
        string tmp=ans.substr(i,n);
        if(tmp==s)
        {
            flag=true;
            break;
        }
    }
    if(!flag)
        return false;
    
    int sum=0;
    for(int len=1;len<=ans.size();len++)
    {
        for(int i=0;i<ans.size()-len+1;i++)
        {
            string tmp=ans.substr(i,len);
            if(tmp<s)
                sum++;
        }
    }
    return sum==k;
}
bool dfs(int depth,int max_depth)
{
    if(depth==max_depth)
    {
        if(check())
            return true;
        return false;
    }
    ans.push_back('1');
    if(dfs(depth+1,max_depth))
        return true;
    ans.pop_back();
    ans.push_back('0');
    if(dfs(depth+1,max_depth))
        return true;
    ans.pop_back();
    return false;
}
void solve1()
{
    ans.clear();
    int depth=n;
    while(!dfs(0,depth))
    {
        depth++;
        if(depth>15)
        {
            cout<<"Impossible"<<endl;
            return ;
        }
    }
    cout<<ans<<endl;
}

//计算长度为len的全0串中有多少个子串的字典序严格小于长度为n的全0串
int calc(int len,int n)
{
    if(len>=n)
        return (2*len-n+2)*(n-1)/2;
    else
        return (len+1)*len/2;
}
void solve2()
{
    ans.clear();
    //一个摩卡串必须包含给定的全0串。如果给定的字符串中字典序严格小于它本身的01串的数量已经超过了k，则摩卡串不可能存在
    if(calc(n,n)>k)
    {
        cout<<"Impossible"<<endl;
        return ;
    }
    for(int i=3000;i>=1;i--)
    {
        if(k==0)
            break;
        while(calc(i,n)<=k)
        {
            for(int j=1;j<=i;j++)
                ans.push_back('0');
            ans.push_back('1');//分割符的作用
            k-=calc(i,n);
        }
    }
    ans.pop_back();//去掉最后一个分割符（满足最短的要求）
    cout<<ans<<endl;
}
void solve()
{
    cin>>n>>k;
    cin>>s;
    //特性A
    if(n<=15)
    {
        solve1();
        return ;
    }
    bool has0=false,has1=false;
    for(char c:s)
    {
        if(c=='0')
            has0=true;
        if(c=='1')
            has1=true;
    }
    //特性B
    if(has0 && !has1)
        solve2();
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    {int c;cin>>c;}
    int T;cin>>T;
    while(T--)
        solve();
    return 0;
}