#include<bits/stdc++.h>
#define int long long
using namespace std;
// #define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
// char buf[1<<23],*p1=buf,*p2=buf;
int read(){int p=0,flg=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-') flg=-1;c=getchar();}while(c>='0'&&c<='9'){p=p*10+c-'0';c=getchar();}return p*flg;}
int c,T,n,k;string s;
void subA(){
    int len=1e9;string ans="";
    function<void(int,string)>dfs=[&](int m,string t){
        if(m>15) return ;
        if(m>=n){
            bool f=0;
            for(int i=0;i+n-1<m;i++){
                bool g=0;
                for(int x=i,y=0;y<n;x++,y++) if(t[x]^s[y]){g=1;break;}
                if(!g){f=1;break;}
            }
            if(f){
                int cnt=0;
                for(int i=0;i<m;i++) for(int j=i;j<m;j++){
                    bool f=0;
                    for(int x=i,y=0;x<=j&&y<n;x++,y++) if(t[x]<s[y]){cnt++;f=1;break;}else if(t[x]>s[y]){f=1;break;}
                    if(!f&&j-i+1<n) cnt++;
                }
                if(cnt==k){
                    if(m<len) len=m,ans=t;
                    return ;
                }
                if(cnt>k) return ;
            }
        }
        string tmp=t;tmp+='0';dfs(m+1,tmp);tmp=t;tmp+='1';dfs(m+1,tmp);
    };dfs(0,"");if(len==1e9) cout<<"Impossible\n";else cout<<ans<<'\n';
}
void subB(){
    if(n==1||(n+2)*(n-1)/2>k){cout<<"Impossible\n";return ;}k-=(n+2)*(n-1)/2;
    string t=s;for(;k>=n-1;k-=n-1) t+='0';
    for(;k;){
        t+='1';
        for(int i=1;i<=k;k-=i,i++) t+='0';
    }
    cout<<t<<'\n';
}
void subC(){
    if((n+2)*(n-1)/2>k){cout<<"Impossible\n";return ;}k-=(n+2)*(n-1)/2;
    int m=1e9,a=0,b=0,c=0;
    for(int x=0;(2*n+x+1)*x/2<=k;x++) for(int z=0;(2*n+x+1)*x/2+x*z+(2*n+z-1)*z/2<=k;z++) for(int y=0;(2*n+x+1)*x/2+x*(y+z)+(2*n+z-1)*z/2+y*(n-1)<=k&&y<=k;y++){
        if((2*n+x+1)*x/2+x*(y+z)+(2*n+z-1)*z/2+y*(n-1)==k){
            if(x+y+z<m) m=x+y+z,a=x,b=y,c=z;
        }
    }
    if(m==1e9){cout<<"Impossible\n";return ;}
    for(int i=1;i<=a;i++) cout<<'0';for(int i=1;i<=n+b;i++) cout<<'1';for(int i=1;i<=c;i++) cout<<'0';cout<<'\n';
}
void subD(){
    int X=count(s.begin(),s.end(),'0'),res=X*(X+1)/2+n-X-1;if(res>k){cout<<"Impossible\n";return ;}k-=res;
    int m=1e9,a=0,b=0,c=0;
    for(int x=0;x*(x+1)/2+x*n<=k;x++) for(int y=0;x*(x+1)/2+x*n+y*(y+1)/2+x*y<=k;y++) for(int z=0;x*(x+1)/2+x*n+y*(y+1)/2+x*y+x*z<=k&&z<=k;z++) if(x*(x+1)/2+x*n+y*(y+1)/2+x*y+x*z==k){
        if(x+y+z<m) m=x+y+z,a=x,b=y,c=z;
    }
    if(m==1e9){cout<<"Impossible\n";return ;}
    for(int i=1;i<=a;i++) cout<<'0';cout<<s;for(int i=1;i<=c;i++) cout<<'1';for(int i=1;i<=b;i++) cout<<'0';cout<<'\n';
}
void solve(){
    n=read();k=read();cin>>s;
    if(c<=3){subA();return ;}
    if(count(s.begin(),s.end(),'0')==n){subB();return ;}
    if(count(s.begin(),s.end(),'1')==n){subC();return ;}
    if(10<=c&&c<=12){subD();return ;}
    cout<<"Impossible\n";
}
signed main(){
    freopen("string.in","r",stdin);freopen("string.out","w",stdout);
    c=read();T=read();while(T--) solve();
    return 0;
}