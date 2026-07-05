#include<bits/stdc++.h>
using namespace std;
const int N=255;
int n,m,a[N],b[N];
namespace baoli{
    bool check(int x){
        deque<int> q;
        for(int i=1;i<=n;++i) q.push_back(a[i]);
        for(int j=0;j<n-m;++j) {
            int v=(x>>j)&1;
            if(v==0) {
                int x=q.front(); q.pop_front();
                int y=q.front(); q.pop_front();
                q.push_back(x^y);
            }
            else {
                int x=q.back(); q.pop_back();
                int y=q.back(); q.pop_back();
                q.push_front(x^y);
            }
        }
        for(int i=1;i<=m;++i) {
            if(b[i]!=q.front()) return 0;
            q.pop_front();
        }
        return 1;
    }
    void solve(){
        cin>>n>>m; int q=n-m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];

        int flag=0;
        for(int i=0;i<(1<<q);++i) {
            if(check(i)) {
                flag=1;
                cout<<"Yes\n";
                for(int j=0;j<q;++j) cout<<((i>>j)&1)+1<<' ';
                cout<<'\n';
                return;
            }
        }
        if(!flag)cout<<"No\n";
    }

}
namespace m1{
    void solve(){
        cin>>n>>m; int q=n-m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];

        int num=0;
        for(int i=1;i<=n;++i) num^=a[i];
        if(num!=b[1]) cout<<"No\n";
        else {
            cout<<"Yes\n";
            for(int i=1;i<n;++i) cout<<1<<' ';
            cout<<'\n';
        }
    }
}
namespace m2{
    void solven0(){
        for(int i=1;i<=n;i+=3) {
            for(int len=1;len<=n;++len) {
                if(len%3==0) continue;
                int num=0,T=len,pos=i;
                while(T--) num^=a[pos],pos=(pos==n?1:pos+1);
                if(num!=b[2]) continue;

                cout<<"Yes\n";
                for(int i=1;i<=n-m;++i) cout<<1<<' ';
                // int L,R,p,q;
                // if(i+len-1<=n) {
                //     L=i,R=i+len-1,p=1,q=n;
                // }
                // else { L=(i+len-1)-n+1,R=i-1,p=1,q=n;}

                //     while(p<=L-2||q>=R+2) {
                //         if(p<=L-2) p+=2,q++,cout<<1<<' ';
                //         if(q>=R+2) q-=2,p--,cout<<2<<' ';
                //     }
                //     // cout<<"qwq\n";
                //     // assert(p==L||q==R);
                //     // printf("L=%d R=%d\n",L,R);
                //     // printf("p=%d q=%d\n",p,q);
                //     if(q==R) L=R=p=1,q=len+1;
                //     else L=R=q=len+1,p=1;
                //     while(p<=L-2||q>=R+2) {
                //         if(p<=L-2) p+=2,q++,cout<<1<<' ';
                //         if(q>=R+2) q-=2,p--,cout<<2<<' ';
                //     }
                //     // assert(p==L||q==R);
                
                    cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
    void solve(){
        cin>>n>>m; int q=n-m;
        for(int i=1;i<=n;++i) cin>>a[i];
        for(int i=1;i<=m;++i) cin>>b[i];
// cerr<<"n="<<n<<"m="<<m<<'\n';
        if(m==1) {
            int num=0;
            for(int i=1;i<=n;++i) num^=a[i];
            if(num!=b[1]) cout<<"No\n";
            else {
                cout<<"Yes\n";
                for(int i=1;i<n;++i) cout<<1<<' ';
                cout<<'\n';
            }
            return;  
        }

        if(n%3==0) {
            solven0(); return;
        }
    }

}
int main(){
    // freopen("night.in","r",stdin);
    // freopen("night.out","w",stdout);
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int id,T; cin>>id>>T;
    while(T--) {
        cerr<<"t="<<T<<'\n';
        if(id<=2) baoli::solve();
        if(id==3) m1::solve();
        if(4<=id&&id<=6) m2::solve();
    }
	return 0;
}