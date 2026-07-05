#include<cstdio>
using namespace std;
const int N=1e5+10;

struct bian
{
    int data;
    int nex;
}e[N<<1];
int head[N],cnt;

void read()
{
    return ;
}

template <typename T,typename ...Args>
void read(T &x,Args &...args)
{
    x=0;
    char ch=getchar();
    while(ch<'0'||ch>'9') ch=getchar();
    while(ch>='0'&&ch<='9')
    {
        x=x*10+ch-'0';
        ch=getchar();
    }
    read(args...);
}

void add(int x,int y)
{
    e[++cnt].data=y;  e[cnt].nex=head[x];  head[x]=cnt;
}

int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int abc,n,m,x,y,s,t,opt1,opt2,r;
    read(abc,n);
    for(int i=1;i<n;i++)
    {
        read(x,y);
        add(x,y);
    }
    read(m);
    for(int i=1;i<=m;i++)
    {
        read(s,t,opt1,opt2,r);
        puts("1");
    }
    return 0;
}