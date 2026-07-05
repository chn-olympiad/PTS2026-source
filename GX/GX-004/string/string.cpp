#include<bits/stdc++.h>
using namespace std;
const int INF=0x3f3f3f3f;
const int N=101100;
const int p=41;

inline int read()
{
    int f=1,x=0; char ch=getchar();
    while(!isdigit(ch)) { if(ch=='-') f=-1;  ch=getchar(); }
    while(isdigit(ch))  { x=x*10+ch-'0';     ch=getchar(); }
    return f*x;
}

char s[N];
int n,k;
int TMP[N],M;

int LEN[N],TOP;
int ANS[N],AS=INF,AN;
void DFS1(int x,int tot,int len)
{
    if(tot==k)
    {
        AS=len; AN=TOP;
        for(int i=1;i<=TOP;i++) ANS[i]=LEN[i];
        return ;
    }
    if(!x || len>=AS) return ;
    if(tot+TMP[x]<=k)
    {
        int pos=upper_bound(TMP+1,TMP+M+1,k-(tot+TMP[x]))-TMP;
        if(pos<=x+1)
        {
            LEN[++TOP]=x;
            DFS1(pos-1,tot+TMP[x],len+x+1);
            TOP--;
        }
    }
    DFS1(x-1,tot,len);
}

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int qN=read(),qQ=read();
    if(qN>=4 && qN<=6)
    {
        while(qQ--)
        {
            n=read(),k=read();
            if(n<2)
            {
                puts("Impossible");
                continue;
            }
            int x=k/(n-1)+(n-2)/2;
            if(x<n)
            {
                puts("Impossible");
                continue;
            }
            if(k%(n-1)==0 && (n-2)%2==0)
            {
                for(int i=1;i<=x;i++) putchar('0');
                putchar('\n');
                continue;
            }
            else
            {
                M=x;
                for(int i=1;i<=x;i++)
                {
                    if(i<n) TMP[i]=i*(i+1)/2;
                    else TMP[i]=(2*i-n+2)*(n-1)/2;
                }
                DFS1(x,0,-1);
                if(!AN)
                {
                    puts("Impossible");
                    continue;
                }
                else
                {
                    for(int i=1;i<=AN;i++)
                    {
                        if(i!=1) putchar('1');
                        for(int j=1;j<=ANS[i];j++)
                          putchar('0');
                    }
                    putchar('\n');
                    continue;
                }
            }
        }
    }
    return 0;
}
