#include<bits/stdc++.h>
#define MAXN 505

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

int c,T,n,m,a[MAXN],b[MAXN],op[MAXN],opAns[MAXN],flag;
deque<int> dq;

void dfs(int p)
{
    if(flag) return ;
    if(p>n-m){
        deque<int> dq1=dq;
        int flag1=0;
        for(int i=1;i<=m;i++){
            if(dq1.front()!=b[i]){
                flag1=1;
                break;
            }
            dq1.pop_front();
        }

        if(flag1==0){
            flag=1;
            for(int i=1;i<=n-m;i++) opAns[i]=op[i];
        }
        return ;
    }

    op[p]=1;
    int tmp1,tmp2;
    tmp1=dq.front(); dq.pop_front();
    tmp2=dq.front(); dq.pop_front();
    dq.push_back(tmp1^tmp2);
    dfs(p+1);
    dq.pop_back();
    dq.push_front(tmp2);
    dq.push_front(tmp1);

    op[p]=2;
    tmp1=dq.back(); dq.pop_back();
    tmp2=dq.back(); dq.pop_back();
    dq.push_front(tmp1^tmp2);
    dfs(p+1);
    dq.pop_front();
    dq.push_back(tmp2);
    dq.push_back(tmp1);

    return ;
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    c=_r(),T=_r();
    while(T--){
        n=_r(),m=_r();
        for(int i=1;i<=n;i++) a[i]=_r();
        for(int i=1;i<=m;i++) b[i]=_r();

        if(c==3){
            int xorS=0;
            for(int i=1;i<=n;i++) xorS^=a[i];
            if(xorS==b[1]){
                _ws("Yes",'\n');
                for(int i=1;i<n;i++) _w(1,' ');
                _ws("",'\n');
            }
            else _ws("No",'\n');
            continue;
        }

        dq=deque<int>();
        for(int i=1;i<=n;i++) dq.push_back(a[i]);
        flag=0;
        dfs(1);
        if(flag){
            _ws("Yes",'\n');
            for(int i=1;i<=n-m;i++) _w(opAns[i],' ');
            _ws("",'\n');
        }
        else _ws("No",'\n');
    }

    return 0;
}