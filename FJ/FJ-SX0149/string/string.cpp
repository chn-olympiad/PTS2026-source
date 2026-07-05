#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
    char c=getchar();
    int ans=0,f=1;
    while(c<48||c>57) (c==45?f=-1:1),c=getchar();
    while(c>=48&&c<=57) ans=(ans<<1)+(ans<<3)+(c^48),c=getchar();
    return ans*f;
}
const int N=20;
string s;
int k;
inline bool check(string s,string t){
    int n=t.size();
    bool flag=0;
    for (int i=0;i<n;i++) for (int j=i;j<n;j++) if (s==t.substr(i,j-i+1)) flag=1;
    if (!flag) return 0;
    int cnt=0;
    for (int i=0;i<n;i++) for (int j=i;j<n;j++) if (t.substr(i,j-i+1)<s) cnt++;
    return cnt==k;
}
inline void solve(){
    int xx=read();k=read();
    cin>>s;
    if (xx>15){puts("Impossible");return ;}
    for (int n=s.size();n<=15;n++){
        for (int j=0;j<(1<<n);j++){
            string t="";
            for (int k=0;k<n;k++) if ((j>>k)&1) t+="1";else t+="0";
            if (check(s,t)){
                cout <<t<<endl;
                return ;
            }
        }
    }
    puts("Impossible");
}
signed main(){
  //freopen("string2.in","r",stdin);
   freopen("string.in","r",stdin);
   freopen("string.out","w",stdout);
    int c=read(),T=read();
    while(T--) solve();
    return 0;
}
