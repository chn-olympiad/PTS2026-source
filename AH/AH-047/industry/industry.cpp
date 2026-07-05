#include <bits/stdc++.h>
using namespace std;
#define int long long
#define len 5050
int n, m, t, a, b, p, q, r, rt, s;
int n1, n2, x[10], y[10], ans;
int check(int g, int a) {
    if(g==rt) return (a==rt?1:2);
    else if(g==a) return 1;
    return (a==rt?2:3);
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin>>t>>n;
    if(n==2) cin>>a>>b,rt=1;
    else {
        cin>>x[0]>>x[1]>>y[0]>>y[1];
        for(int i=0;i<2;i++) for(int j=0;j<2;j++) if(x[i]==y[j]) rt=x[i];
        for(int i=3;i<n;i++) cin>>a>>b;
    }
    cin>>m;
    while(m--) {
        cin>>a>>b>>p>>q>>r, ans=0;
        if(p==0) n1=1, x[1]=a;
        else {
            if(a==b) n1=1, x[1]=a;
            else if(a==rt||b==rt) n1=2, x[1]=a, x[2]=b;
            else n1=3, x[1]=a, x[2]=b, x[3]=rt;
        }
        if(q==0) n2=1, y[1]=b;
        else {
            if(a==b) n2=1, y[1]=b;
            else if(a==rt||b==rt) n2=2, y[1]=a, y[2]=b;
            else n2=3, y[1]=a, y[2]=b, y[3]=rt;
        }
        for(int i=1;i<=n1;i++) for(int j=1;j<=n2;j++) if(check(x[i], y[j])<=r) ans++;
        cout<<ans<<endl;
    }
    return 0;
}
