#include<bits/stdc++.h>
#define reg register
#define mp make_pair
#define ll long long
#define pi pair<int,int>
#define il inline
#define db double
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
mt19937 rd(time(0));
pi a[114514];
signed main(){
    //freopen(".in","r",stdin);
    freopen("perm.in","w",stdout);
    int n=3000;
    cout<<0<<' '<<1<<'\n';
    for(reg int t=1;t<=1;t++){
        cout<<n<<'\n';
        //for(reg int i=1;i<=n;i++)
        //    a[i]=mp(rd(),i-1);
        /*int i=1,w=n-1;
        while(w>0){
            a[i]=mp(0,w);
            w-=2,i++;
        }
        w=0;
        for(;i<=n;i++){
            a[i]=mp(0,w);
            w+=2;
        }*/
        for(reg int i=1;i<=n;i++)
            a[i]=mp(0,i-1);
        //a[1]=mp(0,n-1);
        //sort(a+2,a+1+n);
        for(reg int i=1;i<=n;i++)
            cout<<a[i].second<<' ';
        cout<<'\n';
    }
    return 0;
}
