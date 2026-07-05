#include<bits/stdc++.h>
using namespace std;
const int N = 2005;
int id,T,n,k,limit,can,a[25],tmp,f[N],pre[N],val[N],cnt[N];
string s,ans;
void dfs(int x){
    if(can) return;
    if(x==limit+1){
        int flag = 0, cnt = 0;
        for(int i = 1; i<=limit; i++){
            string tmp = "";
            for(int j = i; j<=limit; j++){
                if(a[j]==0) tmp += '0';
                else tmp += '1';
                if(tmp==s) flag = 1;
                else if(tmp<s) cnt++;
            }
        }
        if(flag && cnt==k) {
            can = 1;
            for(int i = 1; i<=limit; i++) {
                if(a[i]==0) ans += '0';
                else ans += '1';
            }
        }
        return;
    }
    if(can) return;
    a[x] = 0; dfs(x+1); a[x] = 1; dfs(x+1);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>id>>T;
    while(T--){
        cin>>n>>k>>s; can = 0, ans = "";
        if(id<=3){
            for(int i = 1; i<=15; i++){
                limit = i, dfs(1);
                if(can) break;
            }
            if(!can) cout<<"Impossible"<<"\n";
            else cout<<ans<<"\n";
        } else if(id>=4 && id<=6){
            memset(f,0x3f,sizeof(f));
            memset(pre,0,sizeof(pre));
            memset(val,0,sizeof(val));
            memset(cnt,0,sizeof(cnt));
            int tmp = n-1;
            if(n==1 || tmp+(tmp*(tmp+1)/2)>k){
                cout<<"Impossible"<<"\n";
                continue;
            }
            f[0] = 0;
            for(int i = 1; i<tmp; i++){
                for(int j = i*(i+1)/2; j<=k-tmp-(tmp*(tmp+1)/2); j++){
                    if(f[j-i*(i+1)/2]+i+1<f[j]) pre[j] = j-i*(i+1)/2, val[j] = i+1;
                    f[j] = min(f[j], f[j-i*(i+1)/2]+i+1);
                }
            }
            for(int j = tmp; j<=k-tmp-(tmp*(tmp+1)/2); j++){
                if(f[j-tmp]+1<f[j]) pre[j] = j-tmp, val[j] = 1;
                f[j] = min(f[j], f[j-tmp]+1);
            }
            int x = k-tmp-(tmp*(tmp+1)/2);
            while(x) cnt[val[x]]++, x = pre[x];
            cout<<s;
            while(cnt[1]--) cout<<"0";
            for(int i = 2; i<=tmp; i++){
                while(cnt[i]--){
                    cout<<"1";
                    for(int j = 1; j<i; j++) cout<<"0";
                }
            }
            cout<<"\n";
        }
    }
    return 0;
}
