#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define forto(i,a,b) for(int i(a),_##i(b);i<=_##i;i++)
#define forbk(i,a,b) for(int i(a),_##i(b);i>=_##i;i--)
#define forv(i,a) for(int i(0),_##i(a);i<_##i;i++)
#define il inline
#define mkp make_pair
#define eb emplace_back
using namespace std;
il int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||'9'<c){if(c=='-')f=-1;c=getchar();}
    while('0'<=c&&c<='9')x=x*10+(c-'0'),c=getchar();
    return x*f;
}

const int N=255;
int cid,n,m,a[N],b[N],c[N];
il void work(){
    n=read(),m=read();
    forto(i,1,n)a[i]=read();
    forto(i,1,m)b[i]=read();
    if(m==1){
        int s=0;
        forto(i,1,n)s^=a[i];
        if(s!=b[1])puts("No");
        else{
            puts("Yes");
            forto(i,1,n-m)printf("1 ");
            printf("\n");
        }
        return;
    }
    int x,y;
    forv(s,1<<(n-m)){
        deque<int>q;
        forto(i,1,n)q.push_back(a[i]);
        forv(i,n-m){
            if(s>>i&1){
                x=q.front(),q.pop_front(),y=q.front(),q.pop_front();
                q.push_back(x^y);
            }else{
                x=q.back(),q.pop_back(),y=q.back(),q.pop_back();
                q.push_front(x^y);
            }
        }
        bool ok=1;
        forto(i,1,m){
            x=q.front(),q.pop_front();
            if(x!=b[i])ok=0;
        }
        if(ok){
            puts("Yes");
            forv(i,n-m)printf("%d ",(s>>i&1)?1:2);
            printf("\n");
            return;
        }
    }
    puts("No");
}
signed main(){
    freopen("night.in","r",stdin),freopen("night.out","w",stdout);
    cid=read();int t=read();
    while(t--)work();
    return 0;
}