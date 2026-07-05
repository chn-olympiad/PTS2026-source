#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fr(i,s,e) for(int i=s;i<=e;i++)
#define dfr(i,s,e) for(int i=s;i>=e;i--)
const int N=260;
int a[N],b[N];
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,T;
    cin >> c >> T;
    while(T--){
        int n,m;
        cin >> n >> m;
        fr(i,1,n)cin >> a[i];
        fr(i,1,m)cin >> b[i];
        if(m==1){
            int res=0;
            fr(i,1,n)res^=a[i];
            if(res==b[1]){
                cout << "Yes\n";
                fr(i,1,n-1)cout  << 1 << " ";
                cout << endl;
            }
            else cout << "No\n";
        }
        else{
                bool ff=1;
            fr(i,0,(1<<(n-m))-1){
                deque<int> t;
                fr(j,1,n)t.push_back(a[j]);
                fr(j,1,n-m){
                    if((i>>(j-1))&1){
                        int v1=t.back();t.pop_back();int v2=t.back();t.pop_back();
                        t.push_front(v1^v2);
                    }
                    else{
                         int v1=t.front();t.pop_front();int v2=t.front();t.pop_front();
                        t.push_back(v1^v2);
                    }
                }
                bool f=1;
                fr(j,1,m)f&=t[j-1]==b[j];
                if(f){
                    ff=0;
                    cout << "Yes\n";
                   fr(j,1,n-m)cout  << (((i>>(j-1))&1)+1) << " ";
                    cout << endl;
                    break;
                }
            }
            if(ff)cout << "No\n";
        }
    }
    return 0;
}
