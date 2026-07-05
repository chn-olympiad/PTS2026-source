#include <bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int N=200020;
int n,m,c,ans;
int a[N];
string s;
bool stop;
void dfs(string st){
    if(stop)return;
    if(st.size()>=n){
        bool sk=0;
        for(int i=0;i<st.size()-n+1;i++){
            for(int j=i;j<n;j++){
                if(st[j]!=s[j-i]){
                    goto go;
                }
            }
            sk=1;
            break;
            go:;
        }
        if(sk){
            int cnt=0;
            for(int i=0;i<st.size();i++){
                for(int j=i;j<st.size();j++){
                    if(j-i+1>n)break;
                    if(st[j]==s[j-i]&&j-i+1!=n){
                        cnt++;
                    }
                    if(st[j]<s[j-i]){
                        cnt+=st.size()-j;
                        break;
                    }
                }
            }

            if(cnt==m){
                cout<<st<<endl;
                stop=1;
                return;
            }
        }
    }
    if(st.size()>=16){
        return;
    }
    dfs(st+"0");
    dfs(st+"1");
}
void solve(){
    cin>>n>>m;
    cin>>s;
    stop=0;
    dfs("");
    if(!stop)cout<<"Impossible"<<endl;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t=1;
    cin>>c>>t;
    while(t--){
        solve();
    }
    return 0;
}
