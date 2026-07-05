#include<iostream>
#include<deque>
#define debug(x) cerr<<#x<<':'<<(x)<<endl
typedef long long ll;
#define endl '\n'
using namespace std;
int const N=255;
int c,a[N],b[N];
deque<int> A;
void solve() {
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int j=1;j<=m;j++) cin>>b[j];
    if(c<=2) {
        int p[15]={};
        for(int i=0;i<(1<<n-m);i++) {
            for(int j=1;j<=n-m;j++) p[j]=(i>>j-1)&1;
            for(int i=1;i<=n;i++) A.push_back(a[i]);
            for(int i=1;i<=n-m;i++) {
                if(p[i]==0) {
                    int x,y;
                    x=A.front(),A.pop_front();
                    y=A.front(),A.pop_front();
                    A.push_back(x^y);
                } else {
                    int x,y;
                    x=A.back(),A.pop_back();
                    y=A.back(),A.pop_back();
                    A.push_front(x^y);
                }
            }
            bool flag=1;
            for(int i=1;i<=m;i++) {
                int x=A.front();
                A.pop_front();
                if(b[i]!=x) flag=0;
            }
            if(flag) {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<p[i]+1<<' ';
                cout<<endl;
                return;
            }
        }
        cout<<"No"<<endl;
    }
    if(c==3) {
        for(int i=1;i<=n;i++) a[i]^=a[i-1];
        if(a[n]==b[1]) {
            cout<<"Yes"<<endl;
            for(int i=1;i<n;i++) cout<<"1 ";
            cout<<endl;
        } else cout<<"No"<<endl;
    }
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
