#include <bits/stdc++.h>
using namespace std;
const int maxn=310;
int c,t;
int n,m;
int a[maxn],b[maxn];
namespace tp1{
    int l=0,way[maxn];
    bool phiflag=true;
    list<int> op;
    void dfs(int x) {
        if(l==m) {
            int j=1;
            bool flag=true;
            for (int i:op) {
                if(i!=b[j]) {flag=false;break;}
                j++;
            }
            if(flag) phiflag=flag;
            return;
        }
        way[x]=1;int u,v;
        u=op.front(),op.pop_front();
        v=op.front(),op.pop_front();
        op.push_back(u^v);l--;
        dfs(x+1);
        if(phiflag) return;
        op.pop_back();op.push_front(v);op.push_front(u);l++;
        way[x]=2;
        u=op.back(),op.pop_back();
        v=op.back(),op.pop_back();
        op.push_front(u^v);l--;
        dfs(x+1);
        if(phiflag) return;
        op.pop_front();op.push_back(v);op.push_back(u);l++;
    }
    void main() {
        while(t--) {
            cin >> n >> m;l=n;op.clear();phiflag=false;
            for (int i = 1; i <= n; i++) cin >> a[i],op.push_back(a[i]);
            for (int i = 1; i <= m; i++) cin >> b[i];
            dfs(1);
            if(phiflag) {
                cout << "Yes\n";
                for (int i = 1; i <= n-m; i++) cout << way[i] << ' ';
                cout<< '\n';
            } else {cout << "No\n";}
        }
    }
}
namespace tp2{
    void main() {
        while(t--) {
            cin >> n >> m;int cnt=0;
            for (int i = 1; i <= n; i++) cin >> a[i],cnt=cnt^a[i];
            cin >> b[1];
            if(b[1]==cnt) {
                cout << "Yes\n";
                for (int i = 1; i <= n-m; i++) cout << "1 ";
                cout << '\n';
            } else cout << "No\n";
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    if(c>=1&&c<=2) {tp1::main();}
    if(c==3) {tp2::main();}
    return 0;
}