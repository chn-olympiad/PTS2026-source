#include<bits/stdc++.h>
#define int long long
using namespace std;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
char buf[1<<23],*p1=buf,*p2=buf;
int read(){int p=0,flg=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-') flg=-1;c=getchar();}while(c>='0'&&c<='9'){p=p*10+c-'0';c=getchar();}return p*flg;}
int c,T,n,m,a[255],b[255];
void sub1(){
    for(int S=0;S<(1<<n-m);S++){
        deque<int>q;
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        for(int i=1;i<=n-m;i++) if(S>>i-1&1){
            int x=q.back();q.pop_back();x^=q.back();q.pop_back();
            q.push_front(x);
        }else{
            int x=q.front();q.pop_front();x^=q.front();q.pop_front();
            q.push_back(x);
        }
        bool f=0;
        for(int i=1;i<=m;i++){
            if(q.front()^b[i]){f=1;break;}
            q.pop_front();
        }
        if(!f){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++) cout<<(S>>i-1&1)+1<<' ';cout<<'\n';
            return ;
        }
    }
    cout<<"No\n";
}
void subB(){
    if(m==3){
        if(n==3){
            cout<<"Yes\n\n";
        }else{
            cout<<"No\n";
        }
        return ;
    }
    if(m==4){
        int X=0;
        for(int i=4;i<=n;i++) X^=a[i];for(int i=4;i<=m;i++) X^=b[i];if(X){cout<<"No\n";return ;}
        if(n%3!=1){cout<<"No\n";return ;}
        cout<<"Yes\n";
        for(int i=1;i<=(n-m)/3;i++) cout<<"2 2 1 ";cout<<'\n';
        return ;
    }
    if(m==5){
        bool f=0;
        int all=0;for(int i=4;i<=n;i++) all^=a[i];
        for(int i=4,X=0;i<=n;i++){
            X^=a[i];
            if(X==b[4]&&(all^X)==b[5]){f=1;break;}
        }
        if(!f){cout<<"No\n";return ;}
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<1<<' ';cout<<'\n';
        return ;
    }
    cout<<"No\n";
}
void solve(){
    n=read();m=read();for(int i=1;i<=n;i++) a[i]=read();for(int i=1;i<=m;i++) b[i]=read();
    if(m==1){
        int X=0;for(int i=1;i<=n;i++) X^=a[i];
        if(X^b[1]){cout<<"No\n";return ;}
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<1<<' ';cout<<'\n';
        return ;
    }
    if(n<=16){sub1();return ;}
    if(7<=c&&c<=11){subB();return ;}
    int X=0;for(int i=1;i<=n;i++) X^=a[i];for(int i=1;i<=m;i++) X^=b[i];if(X){cout<<"No\n";return ;}
    cout<<"Yes\n";for(int i=1;i<=n-m;i++) cout<<1<<' ';cout<<'\n';
}
signed main(){
    freopen("night.in","r",stdin);freopen("night.out","w",stdout);
    c=read();T=read();while(T--) solve();
    return 0;
}