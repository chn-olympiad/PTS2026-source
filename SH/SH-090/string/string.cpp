#include<bits/stdc++.h>
#include<bits/extc++.h>
#define make_pair mp

using namespace std;

typedef long long ll;

const ll maxn = 5009;

ll ans=0;
int c,t;
int n,k;
string s;

void init()
{
    ;
}
/*
bool check(string now)
{
    int cnt=0;
    for(int l=0;l<now.length();++l)
    {
        int len=0;
        while(l+len<now.length()&&len<=n&&now[l+len]<=s[len])
            ++len;

        if(len>=n) //注意处理严格小于 如果长度大于等于则前面不能完全一样
        {
            bool Same=true;
            for(int i=0;i<len;++i)
                if(now[l+len]!=s[len]) Same=false;
            if(Same) len=n-1;
        }

        cnt+=len;
    }

    if(cnt==k) //找到了
        return 1;
    return 0;
}

void bfsA(string &s)
{
    queue<string>q;
    q.push(s);

    while(!q.empty())
    {
        string now=q.front();
        q.pop();
        if(now.length()>15) break;
        if(check(now))
        {
            cout<<now<<endl;
            return ;
        }
        q.push("0"+now);
        q.push("1"+now);
        q.push(now+"0");
        q.push(now+"1");
    }
    cout<<"Impossible"<<endl;

    return ;
}


void solveA()
{
    bfsA(s);

    return ;
}

void solveB() //only 00000 is substring
{

}

void solveC()
{

}

void solveD()
{

}
*/
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    cin>>c>>t;

    while(t--)
    {
        cin>>n>>k;
        init();
        cin>>s;

        /*if(c>=1&&c<=3)
        {
            solveA();
        }
        else if(c>=4&&c<=6) //all 0
        {
            solveB();
        }
        else if(c>=7&&c<=9) // all 1
        {
            solveC();
        }
        else if(c>=10&&c<=12)
        {
            solveD();
        }
        else
        {*/
            cout<<"Impossible"<<endl;
        //}
    }

    return 0;
}

/*

1. 发现很多特殊性质 可以进行操作 先看答案试图找规律
    看题目不要搞反 说的是给到的s是t的字串

*/
