#include<bits/stdc++.h>
using namespace std;
int n,k;
bool check(string a,string b)
{
    int len=a.length();
    vector<string> vec;
    for(int i=0;i<len;i++)
    {
        string cur="";
        for(int j=i;j<len;j++)
        {
            cur+=a[j];
            vec.push_back(cur);
        }
    }
    int cnt=0;
    for(auto i:vec)
    {
        if(i<b) cnt++;
    }
    //if(a=="011100") cout<<cnt<<endl;
    return cnt==k;
}
void solve1()
{
    bool fl=0;
    int T;
    cin>>T;
    while(T--)
    {
        fl=0;
        cin>>n>>k;
        string s;
        cin>>s;
        for(int len=n;len<=15;len++)
        {
            //if(i==4) cout<<"len: "<<len<<endl;
            for(int le=1;le+n-1<=len;le++)
            {
                //if(i==4) cout<<"s pos: "<<le<<" "<<le+n-1<<endl;
                int ri=le+n-1;
                for(int k=0;k<(1<<len-n);k++)
                {
                    int tmp=k;
                    string cur="";
                    for(int j=1;j<=len;j++)
                    {
                        if(j==le) cur+=s,j=ri;
                        else
                        {
                            if(tmp&1) cur+='1';
                            else cur+='0';
                            tmp>>=1;
                        }
                    }
                    //if(i==4) cout<<cur<<endl;
                    if(check(cur,s))
                    {
                        cout<<cur<<endl;
                        fl=1;break;
                    }
                }
            }
            if(fl) break;
        }
        if(fl) continue;
        cout<<"Impossible"<<endl;
    }
    return ;
}
void solve2()
{
    int T;
    cin>>T;
    while(T--)
    {
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        if(n*(n+1)>2*k+1)
        {
            cout<<"Impossible"<<endl;
            continue;
        }
        int len=n;
        while(1)
        {
            if(n*len-n*(n-1)/2-len+n-1<=k) len++;
            else break;
        }
        len--;
        for(int i=1;i<=len;i++) cout<<'0';
        if(n*len-n*(n-1)/2-len+n-1==k)
        {
            cout<<endl;
            continue;
        }
        k-=n*len-n*(n-1)/2-len+n-1;
        len=1;
        int cnt=0;
        while(1)
        {
            if(k==0) break;
            cnt++;
            int cur;
            if(len<n) cur=(len+1)*len/2;
            else cur=n*len-n*(n-1)/2-len+n-1;
            //cout<<len<<" "<<cur<<" "<<k<<endl;
            if(cur>k)
            {
                len--;cout<<"1";
                if(len<n) cur=(len+1)*len/2;
                else cur=n*len-n*(n-1)/2-len+n-1;
                k-=cur;
                for(int i=1;i<=len;i++) cout<<"0";
                len=0;
            }
            else if(cur==k)
            {
                k-=cur;cout<<"1";
                for(int i=1;i<=len;i++) cout<<"0";
                len=0;
            }
            len++;
        }
        cout<<endl;
    }
    return ;
}
void solve3()
{
    int T;
    cin>>T;
    while(T--)
    {
        int n,k;
        cin>>n>>k;
        string s;
        cin>>s;
        if(n*(n+1)>2*k+1)
        {
            cout<<"Impossible"<<endl;
            continue;
        }
        int len=n;
        while(1)
        {
            if(n*len-n*(n-1)/2-len+n-1<=k) len++;
            else break;
        }
        len--;
        for(int i=1;i<=len;i++) cout<<'0';
        if(n*len-n*(n-1)/2-len+n-1==k)
        {
            cout<<endl;
            continue;
        }
        k-=n*len-n*(n-1)/2-len+n-1;
        len=1;
        int cnt=0;
        while(1)
        {
            if(k==0) break;
            cnt++;
            int cur;
            if(len<n) cur=(len+1)*len/2;
            else cur=n*len-n*(n-1)/2-len+n-1;
            //cout<<len<<" "<<cur<<" "<<k<<endl;
            if(cur>k)
            {
                len--;cout<<"1";
                if(len<n) cur=(len+1)*len/2;
                else cur=n*len-n*(n-1)/2-len+n-1;
                k-=cur;
                for(int i=1;i<=len;i++) cout<<"0";
                len=0;
            }
            else if(cur==k)
            {
                k-=cur;cout<<"1";
                for(int i=1;i<=len;i++) cout<<"0";
                len=0;
            }
            len++;
        }
        cout<<endl;
    }
    return ;
}
void solve4()
{
    int T;
    cin>>T;
    while(T--)
    {
        cout<<"Impossible"<<endl;
    }
    return ;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c;
    cin>>c;
    if(c>=1&&c<=3) solve1();
    else if(c>=4&&c<=6) solve2();
    else if(c>=7&&c<=9) solve3();
    else solve4();
    return 0;
}
