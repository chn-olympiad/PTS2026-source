#include<bits/stdc++.h>
using namespace std;
const int N=207;
int c,T,n,k,maxx;
string strt="00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",ans;
string s;
int check(string x)
{
    int i,j,cnt=0;
    for(i=0;i<x.size();i++)
    {
        for(j=0;j<s.size();j++)
        {
            if(x[i+j]<s[j])
            {
                cnt+=(x.size()-i-j);
                break;
            }
            if(x[i+j]>s[j]) break;
            if(j<s.size()-1) cnt++;
        }
    }
    return cnt;
}
void dfs(int d,string x)
{
    if(d>maxx||d>=ans.size()) return;
    int temp=check(x);
    if(temp==k)
    {
        ans=x;
        return;
    }
    if(temp>k) return;
    dfs(d+1,"0"+x);
    dfs(d+1,"1"+x);
    dfs(d+1,x+"0");
    dfs(d+1,x+"1");
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> T;
    while(T--)
    {
        ans=strt;
        cin >> n >> k >> s;
        if(s==strt.substr(0,s.size()))
        {
            cout << "Impossible" << endl;
            continue;
        }
        for(maxx=s.size()+1;ans==strt&&maxx<=15;maxx++) dfs(s.size(),s);
        if(ans==strt) cout << "Impossible" << endl;
        else cout << ans << endl;
    }
    return 0;
}