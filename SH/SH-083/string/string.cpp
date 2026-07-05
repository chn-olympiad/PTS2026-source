#include<iostream>
#include<vector>
#define debug(x) cerr<<#x<<':'<<(x)<<endl
typedef long long ll;
#define endl '\n'
using namespace std;
string S;
int const N=205;
int c,a[N],n;
bool cmp(int l,int r) {
    int p=0;
    for(int i=l;i<=r;i++) {
        if(S[p]-'0'>a[i]) return 1;
        if(S[p]-'0'<a[i]) return 0;
        p++;
        if(p>=n) return 0;
    }
    if(p<n) return 1;
    return 0;
}
void solve() {
    int k;
    cin>>n>>k>>S;
    if(c<=3) {
        for(int i=n;i<=15;i++) {
            for(int j=0;j<(1<<i);j++) {
                for(int p=1;p<=i;p++) a[p]=(j>>p-1)&1;
                int cnt=0;
                bool exist=0;
                for(int p=1;p+n-1<=i;p++) {
                    bool flag=1;
                    for(int q=0;q<n;q++) if(S[q]-'0'!=a[q+p]) {
                        flag=0;
                        break;
                    }
                    if(flag) {
                        exist=1;
                        break;
                    }
                }
                if(!exist) continue;
                for(int l=1;l<=i;l++)
                    for(int r=l;r<=i;r++) if(cmp(l,r)) cnt++;
                if(cnt==k) {
                    for(int p=1;p<=i;p++) cout<<a[p];
                    cout<<endl;
                    return;
                }
            }
        }
        cout<<"Impossible"<<endl;
    }
    if(c>=4) {
        cout<<"Impossible"<<endl;
    }
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
