#include<bits/stdc++.h>
#define maxn 2000006
#define pii std::pair<int,int>
#define fi first
#define sc second
bool vis[maxn];
int c,T,n,k,flg,len;
std::string s;
std::string t;
inline int read()
{
    int x = 0,f = 1;char ch = getchar();
    while(ch<'0'||ch>'9')f = ch == '-'?-f:f,ch = getchar();
    while(ch>='0'&&ch<='9')x = (x<<3)+(x<<1)+(ch^'0'),ch = getchar();
    return x*f;
}
inline void write(int x)
{
    if(x<0)putchar('-'),x = -x;
    static char sta[35];int top = 0;
    do sta[top++] = x%10,x/=10;while(x);
    while(top)putchar(sta[--top]^'0');
}
inline bool checkis(int p)
{
    for(int i = p;i<p+n;++i)
        if(s[i-p]!=t[i])return false;
    return true;
}
inline bool check()
{
    bool flg = 0;
    for(int i = 0;i+n<=len;++i)
        flg|=checkis(i);
    //std::cout<<t<<' '<<flg<<'\n';
    if(!flg)return false;
    int cnt = 0;
    for(int i = 0;i<len;++i)
    {
        std::string f;
        for(int j = i;j<len;++j)
        {
            f+=t[j];
            if(f<s)++cnt;
        }
    }
    return cnt == k;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c = read(),T = read();
    while(T--)
    {
        n = read(),k = read(),flg = false;
        std::cin>>s;
        for(len = n;len<=15;++len)
        {
            t.resize(len);
            for(int s = 0;s<(1<<len);++s)
            {
                for(int i = 0;i<len;++i)
                    t[i] = (s>>i&1)+'0';
                if(check()){flg = true;break;}
            }
            if(flg)break;
        }
        if(!flg)puts("Impossible");
        else std::cout<<t<<'\n';
    }
    return 0;
}
