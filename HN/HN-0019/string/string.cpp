#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fr first
#define sc second
#define pii pair<int,int>
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
int c,t,n,k;
string s;
bool comp(string x,string y){
    fo(j,0,(int)min(x.size(),y.size())-1){
        if (x[j]==y[j])
            continue;
        if (x[j]=='0')
            return 1;
        return 0;
    }
    return (x.size()<y.size());
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while (t--){
        cin>>n>>k>>s;
        bool flag=0;
        fo(i,n,4){
            fo(T,0,(1ll<<i)-1){
                string t="";
                fo(j,0,i-1)
                    t+=((T>>j)&1)+'0';
                bool sb=0;
                fo(l,0,i-n)
                    sb|=(s==t.substr(l,l+n));
                if (!sb)
                    continue;
                int c=0;
                fo(l,0,i-1)
                    fo(r,l,i-1){
                        string x="";
                        fo(j,l,r)
                            x+=t[j];
                        c+=comp(x,s);
                    }
                if (c==k){
                    cout<<t<<'\n';
                    flag=1;
                    break;
                }
            }
            if (flag)
                break;
        }
        if (!flag)
            cout<<"Impossible\n";
    }
    return 0;
}