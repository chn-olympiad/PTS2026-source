#include<bits/stdc++.h>
#define MAXN 205
#define MAXK 3005
#define int long long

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

struct node{int dat,obj;} dp[MAXK];
int c,T,n,k,v[MAXN],d[MAXN],cnt[MAXN];
string s,Ans;

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    c=_r(),T=_r();
    while(T--){
        n=_r(),k=_r();
        s=_rs();

        if(c>=4 && c<=6){
            if((n+2)*(n-1)/2>k){
                _ws("Impossible",'\n');
                continue;
            }
            k-=(n+2)*(n-1)/2;
            Ans=s;
            for(int i=1;i<n;i++){
                d[i]=i+1;
                v[i]=i*(i+1)/2;
            }
            d[n]=1;
            v[n]=n-1;

            for(int i=1;i<=k;i++){
                dp[i].dat=INT_MAX;
                for(int j=1;j<=n;j++){
                    if(v[j]>i) continue;
                    int num=dp[i-v[j]].dat+d[j];
                    if(num<dp[i].dat) dp[i]=(node){num,j};
                }
            }
            memset(cnt,0,sizeof(cnt));
            int p=k;
            while(p){
                cnt[dp[p].obj]++;
                p-=v[dp[p].obj];
            }
            for(int i=1;i<=cnt[n];i++) Ans.push_back('0');
            for(int i=n-1;i>=1;i--){
                for(int j=1;j<=cnt[i];j++){
                    Ans.push_back('1');
                    for(int kkk=1;kkk<=i;kkk++) Ans.push_back('0');
                }
            }
            _ws(Ans,'\n');
        }
    }

    return 0;
}