#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[255],b[255],xora,xorb,anslist[255],cnt,rt[255],differ;
map<int,int>f;
int main(){
    freopen("night5.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    for(int i=1;i<=t;i++){
        cin >> n >> m;
        xora = xorb = 0;
        for(int i=1;i<=n;i++){
            cin >> a[i];
            xora ^= a[i];
        }
        for(int i=1;i<=m;i++){
            cin >> b[i];
            xorb ^= b[i];
        }
        if(xora != xorb)cout << "No\n";
        else cout << "Yes\n";
        for(int i=1;i<=n-m;i++)cout << "1 ";
        cout << "\n";
    }
    return 0;
}