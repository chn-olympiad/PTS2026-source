#include <bits/stdc++.h>

using namespace std;

bool check(string &s,string &t,int k)
{
    int n=s.size(),m=t.size();
    int cnt=0;
    for(int i=0; i<m; i++)
    {
        for(int j=i; j<m; j++)
        {
            string tmp=t.substr(i,j-i+1);
            if(tmp<s) ++cnt;
            if(cnt>k) return false;
        }
    }
    bool bRet=0;
    for(int i=0; i<m; i++)
    {
        if(t.substr(i,n)==s)
        {
            bRet=1;
            break;
        }
    }
    return bRet&&cnt==k;
}

int K;
string str;
string nowStr;

bool dfs(int x,int len)
{
    if(x>len)
    {
        if(check(str,nowStr,K))
        {
            cout<<nowStr<<"\n";
            return 1;
        }
        return 0;
    }
    bool res=0;
    nowStr.push_back('0');
    res|=dfs(x+1,len);
    nowStr.pop_back();
    if(res) return res;
    nowStr.push_back('1');
    res|=dfs(x+1,len);
    nowStr.pop_back();
    return res;
}

int prep[300];
int cc[2010][2010];

bool B(int n,int k,string &ans)
{
    int mii=-1,mn=1<<30;
    for(int ii=n; cc[ii][n]<=k; ++ii)
    {
        int len=ii;
        int lst=k-cc[ii][n];
        for(int i=n-1; i>=1; i--)
        {
            if(lst>=prep[i])
            {
                int mm=lst/prep[i];
                lst-=mm*prep[i];
                len+=mm+mm*i;
            }
        }
        if(mn>len) mn=len,mii=ii;
    }
    if(mii==-1) return 0;
    ans.clear();
    int lst=k-cc[mii][n];
    for(int i=0; i<mii; i++) ans+='0';
    for(int i=n-1; i>=1; i--)
    {
        if(lst>=prep[i])
        {
            int mm=lst/prep[i];
            lst-=mm*prep[i];
            for(int j=0;j<mm;j++)
            {
                ans+='1';
                for(int k=0;k<i;k++) ans+='0';
            }
        }
    }
    return 1;
}


int solve(int k)
{
    K=k;
    bool bRet=0;
    int len;
    for(len=1; !bRet&&len<=15; len++)
        bRet|=dfs(1,len);
    return bRet;
}

int c,t;

void work()
{
    int n,k;
    cin>>n>>k>>str;
    if(4<=c&&c<=6)
    {
        string ans;
        bool pass=0;
        pass=B(n,k,ans);
        cout<<(pass?ans:"Impossible")<<"\n";
    }
    else
    {
        int tmp=solve(k);
        if(!tmp) cout<<"Impossible\n";
    }
}

int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    for(int i=1; i<=200; i++) prep[i]=i*(i-1)/2+i;
    for(int i=1; i<=2000; i++) cc[i][2]=i;
    for(int j=2; j<=2000; j++) cc[1][j]=1;
    for(int i=1; i<=2000; i++)
        for(int j=2; j<=2000; j++) cc[i][j]=cc[i-1][j-1]+i;
        ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>c>>t;
    while(t--) work();
    return 0;
}
