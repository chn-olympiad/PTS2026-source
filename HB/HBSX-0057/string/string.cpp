#include <bits/stdc++.h>
using namespace std;

int c,t,n,k;
bool s[210];
char ch;
namespace tp1{
    int val(int x) {if(x<n) return (x)*(x+1)/2;else return (n-1)*(2*x-n+2)/2;}
    void main() {
        while(t--) {
            cin >> n >> k;
            for (int i = 1; i <= n; i++) cin >> ch,s[i]=ch-'0';
            if((n-1)*(n+2)/2>k) {cout << "Impossible\n";continue;}
            while(k) {
                int op=1;
                while(val(op)<=k) op++;op--;
                k-=val(op);
                while(op--) cout << 0;
                if(k) cout << 1;
            }
            cout << '\n';
        }
    }
}
namespace tp2{
    bool r[210];
    int l=0;
    int check() {
        if(l<n) return -1;
        int cnt=0;
        bool checker=false;
        for (int i = 1; i <= l; i++) {
            int flag=0;
            for (int j = 1; j <= n; j++) {
                if(r[i+j-1]<=s[j]) cnt++;
                if(r[i+j-1]<s[j]) {flag=1;cnt+=l-(i+j-1);break;}
                if(r[i+j-1]>s[j]) {flag=-1;break;}
            }
            if(flag==0) cnt--,checker=true;
        }
        if(!checker) return -1;
        return cnt;
    }
    int w;
    bool pflag=true;
    void dfs() {
        if(l==w) {
            // for (int i = 1; i <= l; i++) cout << r[i];cout << ' ' << check() << '\n';
            if(check()==k) pflag=false;
            return;
        }
        r[++l]=0;dfs();if(!pflag) return;--l;
        r[++l]=1;dfs();if(!pflag) return;--l;
    }
    void main() {
        while(t--) {
            cin >> n >> k;pflag=true;l=0;
            for (int i = 1; i <= n; i++) cin >> ch,s[i]=ch-'0';
            for (int i = n; i <= 15&&pflag; i++) l=0,w=i,dfs();
            if(!pflag) {for (int i = 1; i <= l; i++) cout << r[i];}
            else cout << "Impossible";cout << '\n';
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin >> c >> t;
    if(c>=4&&c<=6) {tp1::main();}
    if(c>=1&&c<=3) {tp2::main();}
    return 0;
}
//(n^3+3n^2+2n)/6
//((n+1)*n)/2