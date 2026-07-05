#include <bits/stdc++.h>
const int N=205;
using namespace std;
int c,T;
int n,k;
char s[N],t[N];
bool h=0;
inline bool pd(int l)
{
    bool is=0;
    for(int i=0;i+n-1<l;++i)
    {
        bool tmp=1;
        for(int j=i;j<=i+n-1;++j) if(t[j]!=s[j-i]){tmp=0;break;}
        is|=tmp;
    }
    if(!is) return 0;
    int cnt=0;
    for(int i=0;i<l;++i)
    {
        for(int j=i;j<l;++j)
        {
            if(j-i+1<n)
            {
                bool hr=0;
                for(int k=i;k<=j;++k)
                {
                    if(t[k]==s[k-i]) continue;
                    if(t[k]>s[k-i]){hr=1;break;}
                    else{cnt++;hr=1;break;}
                }
                if(!hr) cnt++;
            }
            else
            {
                for(int k=0;k<n;++k)
                {
                    if(t[k+i]==s[k]) continue;
                    if(t[k+i]>s[k]){break;}
                    else{cnt++;break;}
                }
            }
        }
    }
    if(cnt==k) return 1;
    return 0;
}
inline void count(int dep,int l)
{
    if(h) return;
    if(dep==l)
    {
        if(pd(l))
        {
            h=1;
            for(int i=0;i<l;++i) putchar(t[i]);
            putchar(10);
        }
        return;
    }
    t[dep]='0';
    count(dep+1,l);
    t[dep]='1';
    count(dep+1,l);
}
inline void solve()
{
    scanf("%d%d",&n,&k);
    scanf("%s",s);
    h=0;
    if(1<=c && c<=3)
    {
        for(int l=n;l<=15;++l) count(0,l);
        if(!h) printf("Impossible\n");
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--) solve();
    return 0;
}