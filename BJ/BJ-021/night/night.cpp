#include<bits/stdc++.h>
#define up(i,l,r) for(int i=(l);i<=(r);++i)
#define down(i,l,r) for(int i=(l);i>=(r);--i)
#define pi pair<int,int>
#define p1 first
#define p2 second
#define m_p make_pair
#define pb push_back
#define eb emplace_back
using namespace std;
typedef long long ll;
inline ll read(){
    ll x=0;short t=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')t=-1;ch=getchar();}
    while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*t;
}
int n,m,a[255],b[255];
void slv(){
    n=read(),m=read();
    up(i,1,n)a[i]=read();
    up(i,1,m)b[i]=read();
    if(m==1){
        int s=0;
        up(i,1,n)s^=a[i];
        if(s==b[1]){
            cout<<"Yes\n";
            up(i,1,n-1)cout<<"1 ";cout<<endl;
        }else cout<<"No\n";
        return;
    }
    up(i,0,(1<<n-m)-1){
        deque<int>q;
        up(j,1,n)q.pb(a[j]);
        up(k,0,n-m-1){
            int x=(i>>k)&1;
            if(x){
                int a=q.back();q.pop_back();
                int b=q.back();q.pop_back();
                q.push_front(a^b);
            }else{
                int a=q.front();q.pop_front();
                int b=q.front();q.pop_front();
                q.pb(a^b);
            }
        }
        bool ok=1;
        up(i,1,m)ok&=b[i]==q.front(),q.pop_front();
        if(ok){
            cout<<"Yes"<<endl;
            up(j,0,n-m-1)cout<<((i>>j)&1)+1<<" ";cout<<endl;
            return;
        }
    }
    cout<<"No"<<endl;
}
int main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    int c=read(),t=read();while(t--)slv();
    return 0;
}