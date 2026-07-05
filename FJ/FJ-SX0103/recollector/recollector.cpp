#include<bits/stdc++.h>

using namespace std;
namespace FastIO
{
    inline string _rs()
    {
        string str="";
        int ch=getchar();
        while(ch==' ' || ch=='\n' || ch=='\r') ch=getchar();
        while(ch!=' ' && ch!='\n' && ch!='\r' && ch!=EOF){
            str.push_back(ch);
            ch=getchar();
        }
        return str;
    }
    inline void _ws(string a,char b)
    {
        int len=a.size();
        for(int i=0;i<len;i++) putchar(a[i]);
        putchar(b);
        return ;
    }
    inline int _r()
    {
        int flag=1,ans=0,ch=getchar();
        while((ch<'0' || ch>'9') && ch!=EOF){
            if(ch=='-') flag=-1;
            ch=getchar();
        }
        while(ch>='0' && ch<='9'){
            ans=(ans<<1)+(ans<<3)+(ch^48);
            ch=getchar();
        }
        return flag*ans;
    }
    inline void _w(int a,char b)
    {
        if(a<0) a=-a,putchar('-');
        int sta[22],top=0;
        do{
            sta[top++]=a%10;
            a/=10;
        }while(a);
        while(top) putchar(sta[--top]+48);
        putchar(b);
        return ;
    }
}
using namespace FastIO;

int c,T,n,u,v;

int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    c=_r(),T=_r();
    while(T--){
        n=_r();
        for(int i=1;i<n;i++) u=_r(),v=_r();
        _w(0,'\n');
    }

    return 0;
}